#include "../HELPERS/io_helper.hpp"
#include "../HELPERS/socket_helper.hpp"
#include <numbers>

struct Inverter_object_t{
    int CAN_Address;
    int COMMCYCLE;
    AMK_SetPoints_t SetPoints;
    AMK_ActualValues_t ActualValues;
    float actualVelocity;
    float integral_error = 0.0f;
};

void update_status(Inverter_object_t* INVRT_OBJ, unsigned short AMK_Control);

short calculate_rpm(Inverter_object_t* INVRT_OBJ);