#pragma once

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>

#include <cstring>
#include <iostream>
#include <string>
#include <cstdint>

#include "communications.hpp"

constexpr uint16_t kBroadcastPort = 9001;
constexpr const char* kMulticastGroup = "239.255.0.1";

template <typename T>
struct Datagram_t{
    static_assert(sizeof(T) == 8, "Payload must be an 8-byte AMK telegram, either SetPoints or ActualValues");
    unsigned int CAN_Address;
    T payload;
};

int CreateBroadcastSocket();

template <typename T>
bool sendPacket(int sock, Datagram_t<T>& datagram) {

    sockaddr_in dest{};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(kBroadcastPort);
    inet_pton(AF_INET, kMulticastGroup, &dest.sin_addr);

    ssize_t sent = sendto(sock, &datagram, sizeof(datagram), 0, reinterpret_cast<sockaddr*>(&dest), sizeof(dest));
    if (sent < 0) {
        std::cerr << "Sending Packet failed: " << std::strerror(errno) << std::endl;
        return false;
    }

    return true;
}

enum class RecvResult { Ok, NoData, Error };

template <typename T>
RecvResult recvPacket(int sock, Datagram_t<T>& datagram) {

    sockaddr_in src{};
    socklen_t srcLen = sizeof(src);

    ssize_t received = recvfrom(sock, &datagram, sizeof(datagram), 0, reinterpret_cast<sockaddr*>(&src), &srcLen);

    if (received < 0) {
        if (errno == EWOULDBLOCK || errno == EAGAIN) {
            return RecvResult::NoData;
        }
        std::cerr << "recvfrom() failed: " << std::strerror(errno) << std::endl;
        return RecvResult::Error;
    }

    if (static_cast<size_t>(received) != sizeof(datagram)) {
        std::cerr << "recvfrom() got unexpected size: " << received
                   << " bytes, expected " << sizeof(datagram) << std::endl;
        return RecvResult::Error;
    }

    return RecvResult::Ok;
}