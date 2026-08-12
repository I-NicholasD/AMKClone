
#include "control.hpp"


// EXAMPLE Control logic, 
// AUTO START will auto do the correct instant startup
// STATIC Target Velocity and STATIC POSITIVEs and NEGATIVES, DOES NOT USE INPUTS 
AMK_SetPoints_t control(USER_INPUT_STRUCT_t inputs){
    
    AMK_Control_Struct_t Startup_control;
    Startup_control.AMK_bInverterOn = 1;
    Startup_control.AMK_bDcOn = 1;
    Startup_control.AMK_bEnable = 1;
    Startup_control.AMK_bErrorReset = 1;

    unsigned short control_struct_converted = AMK_Control_Struct_2_AMK_Control(Startup_control);
    short TargetVelocity = 12000;

    constexpr float MIN_TORQUE_LIMIT = 0.0f;    // torque limit at zero throttle
    constexpr float MAX_TORQUE_LIMIT = 21.0f;  // torque limit at full throttle - adjust to your real max
    constexpr float THROTTLE_MAX = 100.0f; // confirm this matches your actual input range
    float throttle_clamped = std::clamp(static_cast<float>(inputs.Throttle), 0.0f, THROTTLE_MAX);
    float torque_limit_f = MIN_TORQUE_LIMIT + (MAX_TORQUE_LIMIT - MIN_TORQUE_LIMIT) * (throttle_clamped / THROTTLE_MAX);

    short TorqueLimitPositive = static_cast<short>(torque_limit_f);
    //short TorqueLimitPositive = 10;
   // short TorqueLimitPositive = 10;
    short TorqueLimitNegative = 10;

    if (inputs.RTD == 0){
        control_struct_converted = 0;
        TargetVelocity = 0;
        TorqueLimitPositive = 0;
        TorqueLimitNegative = 0;
    }
    
    AMK_SetPoints_t SetPointsPacket;
    SetPointsPacket.AMK_Control = control_struct_converted;
    SetPointsPacket.AMK_TargetVelocity = TargetVelocity;
    SetPointsPacket.AMK_TorqueLimitNegative = TorqueLimitNegative;
    SetPointsPacket.AMK_TorqueLimitPositive = TorqueLimitPositive;
    
    std::cout << "RTD: " << inputs.RTD << ", Throttle: " << inputs.Throttle << "\n";
    return SetPointsPacket;
}