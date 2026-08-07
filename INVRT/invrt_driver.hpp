#include "../HELPERS/io_helper.hpp"
#include "../HELPERS/socket_helper.hpp"

#include <thread>
#include <atomic>

extern int COMMCYCLE;
extern std::atomic<bool> g_running; 

int invrt_main_loop();


