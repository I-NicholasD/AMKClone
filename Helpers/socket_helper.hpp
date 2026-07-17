#pragma once

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <string>
#include <cstdint>

constexpr uint16_t kBroadcastPort = 9001;
constexpr const char* kMulticastGroup = "239.255.0.1";

int CreateBroadcastSocket();
std::string ReceiveOne(int sock);
bool BroadcastMessage(int sock, const std::string& message);