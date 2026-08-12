#pragma once

#include "communications.hpp"
#include "../common.hpp"

using namespace std;

/**
 * @brief Datagram struct with a generalisable type - 
 * this allows for both ecu and inverter to send setpoints and actual values in same struct.
 */
template <typename T>
struct Datagram_t{
    // checks for payload size
    static_assert(sizeof(T) == 8, "Payload must be an 8-byte AMK telegram, either SetPoints or ActualValues");
    unsigned int can_address;
    T payload;
};

// define broadcast parameters
constexpr uint16_t kBroadcastPort = 9001;
constexpr const char* kMulticastGroup = "239.255.0.1";

/**
 * @brief Function to create a UDP multicast socket that allows broadcasting 
 * @return int - socket id.
 */
int CreateBroadcastSocket();


/**
 * @brief Function to send a datagram on the multicast group
 * @param sock - the socket to broadcast from
 * @param datagram - the generalisable datagram to send
 * @return bool - if the send was sucessfull or not
 */
template <typename T>
bool send_packet(int sock, Datagram_t<T>& datagram) {

    sockaddr_in dest{};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(kBroadcastPort);
    inet_pton(AF_INET, kMulticastGroup, &dest.sin_addr);

    ssize_t sent = sendto(sock, &datagram, sizeof(datagram), 0, reinterpret_cast<sockaddr*>(&dest), sizeof(dest));
    if (sent < 0) {
        cerr << "Sending Packet failed: " << strerror(errno) << endl;
        return false;
    }

    return true;
}

/**
 * @brief enum that allows non-blocking script to parse if the recieved packet wrong or just nodata.
 * OK - data has been sent
 * NoData - no data but the communication is still fine
 * Error - error in communication - shutdown the socket
 */
enum class recv_result_e { Ok, NoData, Error };

/**
 * @brief Function to recv a datagram on the multicast group
 * @param sock - the socket to recieve on
 * @param datagram - the generalisable datagram to fill up with data
 * @return recv_result_e - if the recv was sucessfull or not
 */
template <typename T>
recv_result_e recv_packet(int sock, Datagram_t<T>& datagram) {

    sockaddr_in src{};
    socklen_t srcLen = sizeof(src);

    ssize_t received = recvfrom(sock, &datagram, sizeof(datagram), 0, reinterpret_cast<sockaddr*>(&src), &srcLen);

    if (received < 0) {
        if (errno == EWOULDBLOCK || errno == EAGAIN) {
            return recv_result_e::NoData;
        }
        cerr << "recvfrom() failed: " << strerror(errno) << endl;
        return recv_result_e::Error;
    }

    if (static_cast<size_t>(received) != sizeof(datagram)) {
        cerr << "recvfrom() got unexpected size: " << received
                   << " bytes, expected " << sizeof(datagram) << endl;
        return recv_result_e::Error;
    }

    return recv_result_e::Ok;
}