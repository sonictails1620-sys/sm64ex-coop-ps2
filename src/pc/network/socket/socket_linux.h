#ifndef SOCKET_LINUX_H
#define SOCKET_LINUX_H

#ifdef TARGET_PS2
#include <ps2ip.h>
#include <netman.h>
#include <tcpip.h>
#include <ps2lipc.h>
#include <psxio_rpc.h>
#include <fps2lib.h>
#include <unistd.h>
#include <errno.h>
#define closesocket(fd) lwip_close(fd)
#else
#include <errno.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <unistd.h>
#define closesocket(fd) close(fd)
#endif

#define SOCKET unsigned int
#define INVALID_SOCKET (unsigned int)(-1)
#define SOCKET_LAST_ERROR errno
#define NO_ERROR (0)
#define SOCKADDR struct sockaddr
#define SOCKET_ERROR (-1)
#define SOCKET_EWOULDBLOCK EWOULDBLOCK
#define SOCKET_ECONNRESET ECONNRESET
#define RX_ADDR_SIZE_TYPE unsigned int

#endif
