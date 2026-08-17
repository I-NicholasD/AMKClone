// Program Defined Includes
#include "../GUI/gui.hpp"
#include "../HELPERS/communications.hpp"
#include "../common.hpp"

using namespace std;

/**
 * @brief Function for users to write to control the inverters. 
 * This should take the input, process it to create a correct response for the inverter.
 * @param inputs The throttle and rtd inputs given to the user
 * @return AMK_SetPoints_t Datagram for the ecu main loop to send.
 */
AMK_SetPoints_t control(user_input_t* inputs, AMK_ActualValues_t* inverter_values);