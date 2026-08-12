#pragma once
#include "../HELPERS/communications.hpp"

/**
 * @brief Struct for storing the inputs of the 
 */
struct user_input_t{
    // Ready to Drive (essentially start communicating with the inverter)
    bool RTD;
    // The thro
    int Throttle;
};