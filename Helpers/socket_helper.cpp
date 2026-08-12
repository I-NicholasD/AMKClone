/*
Purpose: To enable socket communication
*/
#include "socket_helper.hpp"

int CreateBroadcastSocket() {

    // create socket for UDP multicast, allow for nonblocking and reusable.
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        std::cerr << "socket() failed: " << std::strerror(errno) << std::endl;
        return -1;
    }

    int reuse = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    #ifdef SO_REUSEPORT
        setsockopt(sock, SOL_SOCKET, SO_REUSEPORT, &reuse, sizeof(reuse));
    #endif
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(kBroadcastPort);

    if (::bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        cerr << "bind() failed: " << strerror(errno) << endl;
        close(sock);
        return -1;
    }

    ip_mreq mreq{};
    if (inet_pton(AF_INET, kMulticastGroup, &mreq.imr_multiaddr) != 1) {
        std::cerr << "inet_pton() failed for multicast group" << std::endl;
        close(sock);
        return -1;
    }
    inet_pton(AF_INET, "127.0.0.1", &mreq.imr_interface);

    if (setsockopt(sock, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq)) < 0) {
        std::cerr << "setsockopt(IP_ADD_MEMBERSHIP) failed: "
                   << std::strerror(errno) << std::endl;
        close(sock);
        return -1;
    }

    in_addr local_interface{};
    inet_pton(AF_INET, "127.0.0.1", &local_interface);
    if (setsockopt(sock, IPPROTO_IP, IP_MULTICAST_IF, &local_interface, sizeof(local_interface)) < 0) {
        std::cerr << "setsockopt(IP_MULTICAST_IF) failed: " << std::strerror(errno) << std::endl;
        close(sock);
        return -1;
    }

    unsigned char loopback_enable = 1;
    setsockopt(sock, IPPROTO_IP, IP_MULTICAST_LOOP, &loopback_enable,
               sizeof(loopback_enable));

    int flags = fcntl(sock, F_GETFL, 0);
    if (flags < 0 || fcntl(sock, F_SETFL, flags | O_NONBLOCK) < 0) {
        std::cerr << "fcntl(O_NONBLOCK) failed: " << std::strerror(errno) << std::endl;
        close(sock);
        return -1;
    }

    return sock;
}