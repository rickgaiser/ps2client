#ifndef __NETWORK_H__
#define __NETWORK_H__

#ifdef _WIN32
 #include <winsock2.h>
 #include <ws2tcpip.h>
 #include <windows.h>
#else
 #include <sys/socket.h>
#endif

 ///////////////////////
 // NETWORK FUNCTIONS //
 ///////////////////////

 int network_startup(void);

 int network_connect(char *hostname, int port, int type);

 // Like network_connect, but give up after timeout_ms (-1: no timeout).
 // Returns -1 if the hostname does not resolve, -2 if the connect fails.
 int network_connect_timeout(char *hostname, int port, int type, int timeout_ms);

 // Returns -2 if the port is in use.
 int network_listen(int port, int type);

 // A UDP port for the datagrams of one ps2 (hostname). On Linux several
 // ps2clients, each with another ps2, share the port: a second one for the
 // same ps2 gets -2, as network_listen for a port in use. With peer_port the
 // socket is connected to that port of the ps2, so that it gets that ps2's
 // datagrams and no other's; without it every sharer gets them (a broadcast)
 // and takes its own with network_receive_from. Elsewhere: network_listen.
 int network_listen_for(char *hostname, int port, int peer_port);

 // The IPv4 address of a hostname (network order) in *ip. Returns -1 if it does not resolve.
 int network_resolve(char *hostname, unsigned int *ip);

 // network_receive, with the sender's IPv4 address (network order) in *from.
 int network_receive_from(int sock, void *buffer, int size, unsigned int *from);

 int network_send(int sock, void *buffer, int size);

 int network_wait(int sock, int timeout);

 int network_receive(int sock, void *buffer, int size);

 // Returns -1 if the connection was closed or failed before size bytes came in.
 int network_receive_all(int sock, void *buffer, int size);

 int network_disconnect(int sock);

#endif
