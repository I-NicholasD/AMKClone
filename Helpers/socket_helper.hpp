#pragma once

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <string>
#include <cstdint>

#include "communications.hpp"

constexpr uint16_t kBroadcastPort = 9001;
constexpr const char* kMulticastGroup = "239.255.0.1";

template <typename T>
struct Datagram{
    static_assert(sizeof(T) == 8, "Payload must be an 8-byte AMK telegram, either SetPoints or ActualValues");
    unsigned int CAN_Address;
    T payload;
};

int CreateBroadcastSocket();
std::string ReceiveOne(int sock);
bool BroadcastMessage(int sock, const std::string& message);

template <typename T>
bool sendPacket(int sock, Datagram<T> datagram);

