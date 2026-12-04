#include "DevConsoleNet.h"

#include <stdio.h>
#include <string.h>

#define LINE_SIZE 512
#define HISTORY_SIZE 20

static char history[HISTORY_SIZE][LINE_SIZE];
static size_t history_count;
static size_t history_next;

static int SendAll(DevSocket socket, const char *data, int size)
{
	int sent = 0;
	while (sent < size)
	{
		int result = DevSocket_Send(socket, data + sent, size - sent);
		if (result <= 0)
			return -1;
		sent += result;
	}
	return 0;
}

static int ReadReply(DevSocket socket, char *buffer, size_t capacity)
{
	size_t size = 0;
	while (size + 1 < capacity)
	{
		int result = DevSocket_Recv(socket, buffer + size, 1);
		if (result <= 0)
			return -1;
		if (buffer[size++] == '\n')
			break;
	}
	buffer[size] = '\0';
	return (int)size;
}

static void RememberCommand(const char *line)
{
	if (!line[0])
		return;
	strncpy(history[history_next], line, LINE_SIZE - 1);
	history[history_next][LINE_SIZE - 1] = '\0';
	history_next = (history_next + 1) % HISTORY_SIZE;
	if (history_count < HISTORY_SIZE)
		history_count++;
}

static const char *HistoryAt(size_t index)
{
	size_t oldest = (history_next + HISTORY_SIZE - history_count) % HISTORY_SIZE;
	return history[(oldest + index) % HISTORY_SIZE];
}

static void PrintHelp(void)
{
	puts("\nSonic Developer Console");
	puts("  status                 Show current zone, act, coordinates, rings and lives");
	puts("  level <zone> <act>     Load a zone (GHZ, LZ, MZ, SLZ, SYZ, SBZ)");
	puts("  special <1-6>          Load a Special Stage directly");
	puts("  warp <x> <y>           Move Sonic to world coordinates");
	puts("  pause | resume         Pause or resume the running level");
	puts("  history                Show recent commands");
	puts("  !!                     Repeat the previous game command");
	puts("  clear                  Clear the terminal");
	puts("  help | exit            Show this help or close the console");
	puts("Shortcuts: s=status, l=level, tp=warp, p=pause, r=resume\n");
}

static void PrintHistory(void)
{
	for (size_t i = 0; i < history_count; i++)
		printf("%2lu  %s\n", (unsigned long)(i + 1), HistoryAt(i));
}

static void LowerAscii(char *text)
{
	for (; *text; text++)
		if (*text >= 'A' && *text <= 'Z')
			*text = (char)(*text - 'A' + 'a');
}

static int PrepareCommand(const char *input, char *output, size_t capacity)
{
	char command[32];
	const char *arg = input;
	size_t token_size = 0;
	while (*arg == ' ' || *arg == '\t')
		arg++;
	while (arg[token_size] && arg[token_size] != ' ' && arg[token_size] != '\t' && token_size + 1 < sizeof(command))
	{
		command[token_size] = arg[token_size];
		token_size++;
	}
	command[token_size] = '\0';
	LowerAscii(command);
	arg += token_size;
	while (*arg == ' ' || *arg == '\t')
		arg++;

	if (strcmp(command, "help") == 0 || strcmp(command, "h") == 0)
	{
		PrintHelp();
		return 0;
	}
	if (strcmp(command, "history") == 0)
	{
		PrintHistory();
		return 0;
	}
	if (strcmp(command, "clear") == 0 || strcmp(command, "cls") == 0)
	{
		fputs("\033[2J\033[H", stdout);
		return 0;
	}
	if (strcmp(command, "exit") == 0 || strcmp(command, "quit") == 0 || strcmp(command, "q") == 0)
		return -1;
	if (strcmp(command, "!!") == 0)
	{
		if (history_count == 0)
		{
			puts("No previous game command.");
			return 0;
		}
		strncpy(output, HistoryAt(history_count - 1), capacity - 1);
		output[capacity - 1] = '\0';
		printf("%s\n", output);
		return 1;
	}

	const char *remote = command;
	if (strcmp(command, "s") == 0) remote = "status";
	else if (strcmp(command, "l") == 0) remote = "level";
	else if (strcmp(command, "tp") == 0) remote = "warp";
	else if (strcmp(command, "p") == 0) remote = "pause";
	else if (strcmp(command, "r") == 0) remote = "resume";

	int written = snprintf(output, capacity, "%s%s%s\n", remote, *arg ? " " : "", arg);
	return written > 0 && (size_t)written < capacity ? 1 : 0;
}

static DevSocket ConnectToGame(void)
{
	struct sockaddr_in address;
	memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	address.sin_port = htons(DEV_CONSOLE_PORT);
	address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

	for (;;)
	{
		DevSocket socket_handle = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_handle != DEV_INVALID_SOCKET && connect(socket_handle, (struct sockaddr*)&address, sizeof(address)) == 0)
		{
			DevSocket_Prepare(socket_handle);
			return socket_handle;
		}
		if (socket_handle != DEV_INVALID_SOCKET)
			DevSocket_Close(socket_handle);

		char answer[16];
		printf("SoniCPort isn't running. Start the game, then press Enter to retry (q to quit): ");
		fflush(stdout);
		if (fgets(answer, sizeof(answer), stdin) == NULL || answer[0] == 'q' || answer[0] == 'Q')
			return DEV_INVALID_SOCKET;
	}
}

int main(void)
{
	if (DevNet_Init() != 0)
	{
		fprintf(stderr, "Could not initialize sockets.\n");
		return 1;
	}

	DevSocket socket_handle = ConnectToGame();
	if (socket_handle == DEV_INVALID_SOCKET)
	{
		DevNet_Quit();
		return 0;
	}

	char response[LINE_SIZE];
	if (ReadReply(socket_handle, response, sizeof(response)) < 0)
	{
		fprintf(stderr, "Connected, but the game closed the console connection.\n");
		DevSocket_Close(socket_handle);
		DevNet_Quit();
		return 1;
	}

	fputs("\nSonic Developer Console  |  connected to 127.0.0.1\n", stdout);
	fputs(response, stdout);
	PrintHelp();

	char line[LINE_SIZE];
	char command[LINE_SIZE];
	for (;;)
	{
		fputs("sonic-dev> ", stdout);
		fflush(stdout);
		if (fgets(line, sizeof(line), stdin) == NULL)
			break;
		line[strcspn(line, "\r\n")] = '\0';

		int action = PrepareCommand(line, command, sizeof(command));
		if (action < 0)
			break;
		if (action == 0)
			continue;

		RememberCommand(command);
		if (SendAll(socket_handle, command, (int)strlen(command)) != 0 || ReadReply(socket_handle, response, sizeof(response)) < 0)
		{
			fprintf(stderr, "Connection lost. Restart SoniCPort and reconnect the console.\n");
			break;
		}
		fputs(response, stdout);
	}

	DevSocket_Close(socket_handle);
	DevNet_Quit();
	return 0;
}
