
#include "control.hpp"


// EXAMPLE Control logic, 
// AUTO START will auto do the correct instant startup
// STATIC Target Velocity and STATIC POSITIVEs and NEGATIVES, DOES NOT USE INPUTS 
AMK_SetPoints_t control(USER_INPUT_STRUCT_t inputs){
    
    AMK_Control_Struct_t Startup_control;
    Startup_control.AMK_bInverterOn = true;
    Startup_control.AMK_bDcOn = true;
    Startup_control.AMK_bEnable = true;
    Startup_control.AMK_bErrorReset = false;


    unsigned short control_struct_converted = AMK_Control_Struct_2_AMK_Control(Startup_control);
    
    short TargetVelocity = 12000;
    short TorqueLimitPositive = 10;
    short TorqueLimitNegative = 10;
    
    
    AMK_SetPoints_t SetPointsPacket;
    SetPointsPacket.AMK_Control = control_struct_converted;
    SetPointsPacket.AMK_TargetVelocity = TargetVelocity;
    SetPointsPacket.AMK_TorqueLimitNegative = TorqueLimitNegative;
    SetPointsPacket.AMK_TorqueLimitPositive = TorqueLimitPositive;
    
    std::cout << "RTD: " << inputs.RTD << ", Throttle: " << inputs.Throttle << "\n";
    return SetPointsPacket;
}