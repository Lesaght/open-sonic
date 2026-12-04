#pragma once

#include <stdint.h>

#define DEV_CONSOLE_PORT 47191

#ifdef _WIN32
	#include <winsock2.h>
	#include <ws2tcpip.h>
	typedef SOCKET DevSocket;
	#define DEV_INVALID_SOCKET INVALID_SOCKET
	static int DevNet_Init(void)
	{
		WSADATA data;
		return WSAStartup(MAKEWORD(2, 2), &data);
	}
	static void DevNet_Quit(void) { WSACleanup(); }
	static int DevSocket_SetNonblocking(DevSocket socket)
	{
		u_long enabled = 1;
		return ioctlsocket(socket, FIONBIO, &enabled);
	}
	static void DevSocket_Prepare(DevSocket socket) { (void)socket; }
	static int DevSocket_WouldBlock(void) { return WSAGetLastError() == WSAEWOULDBLOCK; }
	static int DevSocket_Send(DevSocket socket, const char *data, int size)
	{
		return send(socket, data, size, 0);
	}
	static int DevSocket_Recv(DevSocket socket, char *data, int size)
	{
		return recv(socket, data, size, 0);
	}
	static void DevSocket_Close(DevSocket socket) { closesocket(socket); }
#else
	#include <errno.h>
	#include <fcntl.h>
	#include <sys/socket.h>
	#include <netinet/in.h>
	#include <arpa/inet.h>
	#include <unistd.h>
	typedef int DevSocket;
	#define DEV_INVALID_SOCKET (-1)
	static int DevNet_Init(void) { return 0; }
	static void DevNet_Quit(void) { }
	static int DevSocket_SetNonblocking(DevSocket socket)
	{
		int flags = fcntl(socket, F_GETFL, 0);
		return flags < 0 ? -1 : fcntl(socket, F_SETFL, flags | O_NONBLOCK);
	}
	static void DevSocket_Prepare(DevSocket socket)
	{
		#ifdef SO_NOSIGPIPE
			int enabled = 1;
			setsockopt(socket, SOL_SOCKET, SO_NOSIGPIPE, &enabled, sizeof(enabled));
		#else
			(void)socket;
		#endif
	}
	static int DevSocket_WouldBlock(void)
	{
		return errno == EAGAIN || errno == EWOULDBLOCK;
	}
	static int DevSocket_Send(DevSocket socket, const char *data, int size)
	{
		return (int)send(socket, data, (size_t)size, 0);
	}
	static int DevSocket_Recv(DevSocket socket, char *data, int size)
	{
		return (int)recv(socket, data, (size_t)size, 0);
	}
	static void DevSocket_Close(DevSocket socket) { close(socket); }
#endif
