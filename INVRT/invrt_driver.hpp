#include "../HELPERS/io_helper.hpp"
#include "../HELPERS/socket_helper.hpp"
#include "../common.hpp"
#include "invrt_behaviour.hpp"

using namespace std;

extern atomic<bool> gui_running; 

/**
 * @brief Thread Representing the main driving loop of the inverter - AMK Motion FSAE RACING KIT Inverter . Reading and Sending to the ecu.
 * @return runtime status
 */
int invrt_main_loop();
