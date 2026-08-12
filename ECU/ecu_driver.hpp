#include "../HELPERS/io_helper.hpp"
#include "../HELPERS/socket_helper.hpp"
#include "../GUI/gui.hpp"

#include "control.hpp"

#include <thread>
#include <atomic>

extern std::atomic<bool> gui_running; 
extern std::atomic<USER_INPUT_STRUCT_t> gui_inputs; 
extern std::atomic<AMK_ActualValues_t> gui_display; 

struct ECU_object_t{
    int CAN_Address;
    int COMMCYCLE;
    AMK_SetPoints_t SetPoints;
    AMK_ActualValues_t ActualValues;
    USER_INPUT_STRUCT_t local_inputs;
};

int ecu_main_loop();

