#include "../HELPERS/io_helper.hpp"
#include "../HELPERS/socket_helper.hpp"
#include "../GUI/gui.hpp"

#include "control.hpp"

#include <thread>
#include <atomic>

extern int COMMCYCLE;
extern std::atomic<bool> g_running; 
extern std::atomic<USER_INPUT_STRUCT_t> INPUTS; 

int ecu_main_loop();

