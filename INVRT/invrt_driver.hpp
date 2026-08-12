#include "../HELPERS/io_helper.hpp"
#include "../HELPERS/socket_helper.hpp"
#include "invrt_behaviour.hpp"

#include <thread>
#include <atomic>

extern std::atomic<bool> gui_running; 

int invrt_main_loop();
