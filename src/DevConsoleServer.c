#include "DevConsole.h"
#include "Backend/Sound.h"
#include "SaveGame.h"

#include "DevConsoleNet.h"
#include "Game.h"
#include "Level.h"
#include "LevelScroll.h"
#include "Object.h"
#include "SpecialStage.h"
#include "GM_Special.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static DevSocket listen_socket = DEV_INVALID_SOCKET;
static DevSocket client_socket = DEV_INVALID_SOCKET;
static char command_buffer[512];
static size_t command_size;

static const char *ZoneName(uint16_t zone)
{
	static const char *const names[] = {"GHZ", "LZ", "MZ", "SLZ", "SYZ", "SBZ", "END"};
	return zone < sizeof(names) / sizeof(names[0]) ? names[zone] : "UNKNOWN";
}

static void Reply(const char *message)
{
	if (client_socket == DEV_INVALID_SOCKET)
		return;
	DevSocket_Send(client_socket, message, (int)strlen(message));
}

static int ParseZone(const char *name, uint16_t *zone)
{
	static const char *const names[] = {"GHZ", "LZ", "MZ", "SLZ", "SYZ", "SBZ", "END"};
	char normalized[16];
	size_t length = strlen(name);
	if (length >= sizeof(normalized))
		return 0;
	for (size_t i = 0; i <= length; i++)
		normalized[i] = (char)toupper((unsigned char)name[i]);
	for (uint16_t i = 0; i < sizeof(names) / sizeof(names[0]); i++)
	{
		if (strcmp(normalized, names[i]) == 0)
		{
			*zone = i;
			return 1;
		}
	}
	return 0;
}

static void ResetGameForLevelCommand(void)
{
	SaveGame_SetActive(false);
	demo = 0;
	lives = 3;
	rings = 0;
	score = 0;
	continues = 0;
	level_time.pad = level_time.min = level_time.sec = level_time.frame = 0;
	last_lamp = 0;
	game_paused = false;
	Sound_SetPaused(0);
}

static void ProcessCommand(char *line)
{
	char command[24] = {0};
	if (sscanf(line, "%23s", command) != 1)
		return;

	if (strcmp(command, "help") == 0)
	{
		Reply("Commands: help, status, level <GHZ|LZ|MZ|SLZ|SYZ|SBZ> <act>, special <1-6>, warp <x> <y>, pause, resume\n");
	}
	else if (strcmp(command, "capture") == 0)
	{
		Reply(VDP_SaveFrame(getenv("SONIC_CAPTURE_PATH")) ? "Frame saved.\n" :
			"Set SONIC_CAPTURE_PATH to a new PPM file before starting the game.\n");
	}
	else if (strcmp(command, "status") == 0)
	{
		if ((gamemode & 0x7F) == GameMode_Level || (gamemode & 0x7F) == GameMode_Demo)
		{
			char response[192];
			snprintf(response, sizeof(response), "mode=level zone=%s act=%u x=%d y=%d rings=%u lives=%u paused=%u camera=%d,%d frame=%u ready=%d boss=%u\n",
				ZoneName(LEVEL_ZONE(level_id)), (unsigned int)LEVEL_ACT(level_id) + 1,
				player->pos.l.x.f.u, player->pos.l.y.f.u, rings, lives, game_paused != 0,
				scrpos_x.f.u, scrpos_y.f.u, frame_count,
				!restart && !(gamemode & 0x80) && player->type == ObjId_Sonic, boss_status);
			Reply(response);
		}
		else if ((gamemode & 0x7F) == GameMode_Special)
		{
			char response[64];
			const unsigned int stage = last_special == 0 ? 6 : last_special;
			snprintf(response, sizeof(response), "mode=special stage=%u paused=%u\n", stage, game_paused != 0);
			Reply(response);
		}
		else
		{
			Reply((gamemode & 0x7F) == GameMode_Title ? "mode=title\n" : "mode=other\n");
		}
	}
	else if (strcmp(command, "level") == 0)
	{
		char zone_name[16] = {0};
		int act;
		uint16_t zone;
		if (sscanf(line, "%*s %15s %d", zone_name, &act) != 2 || !ParseZone(zone_name, &zone))
		{
			Reply("Usage: level <GHZ|LZ|MZ|SLZ|SYZ|SBZ> <act>\n");
			return;
		}
		int max_act = zone == ZoneId_LZ ? 4 : (zone == ZoneId_EndZ ? 2 : 3);
		if (zone == ZoneId_EndZ || act < 1 || act > max_act)
		{
			Reply("Invalid zone or act. LZ accepts acts 1-4; other zones accept 1-3.\n");
			return;
		}
		level_id = LEVEL_ID(zone, act - 1);
		ResetGameForLevelCommand();
		gamemode = GameMode_Level;
		restart = true;
		Reply("Loading requested level.\n");
	}
	else if (strcmp(command, "special") == 0)
	{
		int stage;
		if (sscanf(line, "%*s %d", &stage) != 1 || stage < 1 || stage > 6)
		{
			Reply("Usage: special <1-6>\n");
			return;
		}
		last_special = (uint8_t)(stage - 1);
		/* A direct test must not skip layouts because of emerald state left by
		 * an earlier run.  Normal game entry keeps the original progression. */
		emeralds = 0;
		memset(emerald_list, 0, sizeof(emerald_list));
		ResetGameForLevelCommand();
		gamemode = GameMode_Special;
		GM_SpecialReload();
		Reply("Loading requested special stage.\n");
	}
	else if (strcmp(command, "warp") == 0)
	{
		long x, y;
		if (sscanf(line, "%*s %ld %ld", &x, &y) != 2 || x < 0 || x > 0x7FFF || y < 0 || y > 0x7FFF)
		{
			Reply("Usage: warp <x> <y> (0-32767)\n");
			return;
		}
		if ((gamemode & 0x7F) != GameMode_Level && (gamemode & 0x7F) != GameMode_Demo)
		{
			Reply("Warp is available only while a level is running.\n");
			return;
		}
		player->pos.l.x.f.u = (int16_t)x;
		player->pos.l.y.f.u = (int16_t)y;
		Reply("Player moved.\n");
	}
	else if (strcmp(command, "pause") == 0)
	{
		game_paused = true;
		Sound_SetPaused(1);
		Reply("Paused.\n");
	}
	else if (strcmp(command, "resume") == 0)
	{
		game_paused = false;
		Sound_SetPaused(0);
		Reply("Resumed.\n");
	}
	else
	{
		Reply("Unknown command. Type help.\n");
	}
}

void DevConsole_Init(void)
{
	struct sockaddr_in address;
	int reuse = 1;
	if (DevNet_Init() != 0)
		return;

	listen_socket = socket(AF_INET, SOCK_STREAM, 0);
	if (listen_socket == DEV_INVALID_SOCKET)
		return;

	setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse));
	memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	address.sin_port = htons(DEV_CONSOLE_PORT);
	address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	if (bind(listen_socket, (struct sockaddr*)&address, sizeof(address)) != 0 || listen(listen_socket, 1) != 0 || DevSocket_SetNonblocking(listen_socket) != 0)
	{
		DevSocket_Close(listen_socket);
		listen_socket = DEV_INVALID_SOCKET;
		return;
	}
	puts("Developer console listening on 127.0.0.1:47191");
}

void DevConsole_Poll(void)
{
	if (listen_socket == DEV_INVALID_SOCKET)
		return;

	if (client_socket == DEV_INVALID_SOCKET)
	{
		client_socket = accept(listen_socket, NULL, NULL);
		if (client_socket == DEV_INVALID_SOCKET)
			return;
		DevSocket_Prepare(client_socket);
		DevSocket_SetNonblocking(client_socket);
		command_size = 0;
		Reply("Sonic developer console connected. Type help.\n");
	}

	char input[256];
	int received = DevSocket_Recv(client_socket, input, sizeof(input));
	if (received == 0 || (received < 0 && !DevSocket_WouldBlock()))
	{
		DevSocket_Close(client_socket);
		client_socket = DEV_INVALID_SOCKET;
		command_size = 0;
		return;
	}
	if (received < 0)
		return;

	for (int i = 0; i < received; i++)
	{
		char ch = input[i];
		if (ch == '\r')
			continue;
		if (ch == '\n')
		{
			command_buffer[command_size] = '\0';
			ProcessCommand(command_buffer);
			command_size = 0;
		}
		else if (command_size + 1 < sizeof(command_buffer))
		{
			command_buffer[command_size++] = ch;
		}
	}
}

void DevConsole_Quit(void)
{
	if (client_socket != DEV_INVALID_SOCKET)
		DevSocket_Close(client_socket);
	if (listen_socket != DEV_INVALID_SOCKET)
		DevSocket_Close(listen_socket);
	DevNet_Quit();
}
