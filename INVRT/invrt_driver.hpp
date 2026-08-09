#include "../HELPERS/io_helper.hpp"
#include "../HELPERS/socket_helper.hpp"

#include <thread>
#include <atomic>

extern std::atomic<bool> gui_running; 

struct Inverter_object_t{
    int CAN_Address;
    int COMMCYCLE;
    AMK_SetPoints_t SetPoints;
    AMK_ActualValues_t ActualValues;
};

int invrt_main_loop();
void update_status(Inverter_object_t* INVRT_OBJ, unsigned short AMK_Control);
