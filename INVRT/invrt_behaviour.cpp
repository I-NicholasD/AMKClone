#include "invrt_behaviour.hpp"

void update_status(Inverter_object_t* INVRT_OBJ, unsigned short AMK_Control){
    
    // Take Integer and Deconstruct into a structure
    AMK_Control_Struct_t value = AMK_Control_2_AMK_Control_Struct(AMK_Control);

    AMK_Status_Struct_t status_temp = AMK_Status_2_AMK_Status_Struct(INVRT_OBJ->ActualValues.AMK_Status);

    status_temp.AMK_bSystemReady = 1;

    if (status_temp.AMK_bSystemReady == 1 && value.AMK_bDcOn == 1){
        status_temp.AMK_bDcOn = 1;
        status_temp.AMK_bQuitDcOn = 1;
    }
    else{
        status_temp.AMK_bDcOn = 0;
        status_temp.AMK_bQuitDcOn = 0;
    }

    if (status_temp.AMK_bQuitDcOn == 1 && value.AMK_bEnable == 1 && value.AMK_bInverterOn == 1){
        status_temp.AMK_bInverterOn = 1;
        status_temp.AMK_bQuitInverterOn = 1;
    }
    else{
        status_temp.AMK_bInverterOn = 0;
        status_temp.AMK_bQuitInverterOn = 0;
    }

    if (value.AMK_bErrorReset == 1){
        status_temp.AMK_bError = 0;
        status_temp.AMK_bWarn = 0;
        INVRT_OBJ->ActualValues.AMK_ErrorInfo = 0x000;
    }

    INVRT_OBJ->ActualValues.AMK_Status = AMK_Status_Struct_2_AMK_Status(status_temp);
}


// Formula created with help OF Vinh Phuc (PETER) Truong, Performance Junior.
short calculate_rpm(Inverter_object_t* INVRT_OBJ){
    short rpm = 0;

    /*

    // Calculate Torque Required to reached RPM;
    int torque_calculated = 0;
    int rated_torque = 9.8;
    float motor_inertia = 2.74e-4;  
    float motor_load = 0.00; 
    float viscous_friction_coefficient = 0.00;
    float f_PWM = 8000.0;

    float motor_total = motor_inertia + motor_load;
    float  current_speed = INVRT_OBJ->ActualValues.AMK_ActualVelocity * (2.0 * std::numbers::pi / 60.0);
    float T_motor = D * rated_torque; %available_torque;
    float T_friction = viscous_friction_coefficient * current_speed;

    // Cap to within limits
    int torque_limited = 0;
    if (torque_calculated >= INVRT_OBJ->SetPoints.AMK_TorqueLimitPositive){
        torque_limited = INVRT_OBJ->SetPoints.AMK_TorqueLimitPositive;
    }
    else if (torque_calculated <= INVRT_OBJ->SetPoints.AMK_TorqueLimitPositive){
        torque_limited = INVRT_OBJ->SetPoints.AMK_TorqueLimitNegative;
    }
    else{
        torque_limited = torque_calculated;   
    }

    // Apply torque to get current RPM;

    */

    return rpm;
}