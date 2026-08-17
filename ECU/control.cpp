

/*
AMKClone - Control script for the AMKClone Project.
Purpose: For applicants to create a datagram based off the throttle inputs and datasheets. 
Given is an example of a semi-functioning control function.
*/

#include "control.hpp"

AMK_SetPoints_t control(user_input_t* inputs, AMK_ActualValues_t* inverter_values){
    
    // Create a control struct for the AMK_control word
    AMK_Control_Struct_t Startup_control;

    // Example Method of the bits needing to be set
    Startup_control.AMK_bInverterOn = 1;
    Startup_control.AMK_bDcOn = 1;
    Startup_control.AMK_bEnable = 1;
    Startup_control.AMK_bErrorReset = 0;

    // Convert Struct to a short so that matches the real life bits
    unsigned short control_struct_converted = AMK_Control_Struct_2_AMK_Control(Startup_control);
    
    // Set an example target velocity and torque limit values
    short TargetVelocity = 25000;
    short TorqueLimitPositive = 10;
    short TorqueLimitNegative = 10;

    // If RTD is 0 just automatically set values to 0 
    if (inputs->RTD == 0){
        control_struct_converted = 0;
        TargetVelocity = 0;
        TorqueLimitPositive = 0;
        TorqueLimitNegative = 0;
    }
    
    // Create a Setpoints packet to combine all this information
    AMK_SetPoints_t SetPointsPacket;
    SetPointsPacket.AMK_Control = control_struct_converted;
    SetPointsPacket.AMK_TargetVelocity = TargetVelocity;
    SetPointsPacket.AMK_TorqueLimitNegative = TorqueLimitNegative;
    SetPointsPacket.AMK_TorqueLimitPositive = TorqueLimitPositive;

    // Return the datagram for ECU to send to Inverter.
    return SetPointsPacket;
}