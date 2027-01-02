extern int ioctl(int s, long cmd, void *argp);
#include <sys/ioctl.h>
#ifndef FIONBIO
#define FIONBIO 0x8004667E
#endif
#include <stdio.h>
#include <unistd.h>
#ifndef SOCKET_LINUX_H
#define SOCKET_LINUX_H

#ifdef TARGET_PS2
#include <ps2ip.h>
#undef write
#undef read
#undef close
#undef connect
#undef bind
#undef send
#undef recv
#undef select
#include <netman.h>
#include <tcpip.h>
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

#ifndef INET_ADDRSTRLEN
#define INET_ADDRSTRLEN 16
#endif
static inline char *inet_ntoa(struct in_addr in) { static char b[16]; unsigned int a = in.s_addr; snprintf(b, 16, "%u.%u.%u.%u", a & 0xFF, (a >> 8) & 0xFF, (a >> 16) & 0xFF, (a >> 24) & 0xFF); return b; }

static inline unsigned int inet_addr(const char *cp) { unsigned int a=0,b=0,c=0,d=0; if (cp == NULL || sscanf(cp, "0.0.0.0", &a, &b, &c, &d) != 4) return 0xFFFFFFFF; return (a&0xFF)|((b&0xFF)<<8)|((c&0xFF)<<16)|((d&0xFF)<<24); }
