#include "socket_helper.hpp"

int CreateBroadcastSocket() {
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

    if (bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "bind() failed: " << std::strerror(errno) << std::endl;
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

    // --- NEW BLOCK STARTS HERE ---
    in_addr local_interface{};
    inet_pton(AF_INET, "127.0.0.1", &local_interface);
    if (setsockopt(sock, IPPROTO_IP, IP_MULTICAST_IF, &local_interface, sizeof(local_interface)) < 0) {
        std::cerr << "setsockopt(IP_MULTICAST_IF) failed: " << std::strerror(errno) << std::endl;
        close(sock);
        return -1;
    }
    // --- NEW BLOCK ENDS HERE ---

    unsigned char loopback_enable = 1;
    setsockopt(sock, IPPROTO_IP, IP_MULTICAST_LOOP, &loopback_enable,
               sizeof(loopback_enable));

    timeval tv{};
    tv.tv_sec = 0;
    tv.tv_usec = 200000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    return sock;
}

std::string ReceiveOne(int sock) {
    char buffer[4096];
    sockaddr_in sender{};
    socklen_t sender_len = sizeof(sender);

    ssize_t n = recvfrom(sock, buffer, sizeof(buffer), 0,
                          reinterpret_cast<sockaddr*>(&sender), &sender_len);
    if (n < 0) return "";
    return std::string(buffer, static_cast<size_t>(n));
}

bool BroadcastMessage(int sock, const std::string& message) {
    sockaddr_in dest{};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(kBroadcastPort);
    inet_pton(AF_INET, kMulticastGroup, &dest.sin_addr);

    ssize_t sent = sendto(sock, message.data(), message.size(), 0,
                           reinterpret_cast<sockaddr*>(&dest), sizeof(dest));
    if (sent < 0) {
        std::cerr << "sendto() failed: " << std::strerror(errno) << std::endl;
        return false;
    }
    return true;
}

template <typename T>
bool sendPacket(int sock, Datagram<T> datagram){
    return true;
}
