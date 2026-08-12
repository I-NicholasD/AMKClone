/*
Purpose: To hold all inverter behaviour
*/
#include "invrt_behaviour.hpp"

void update_status(INVRT_object_t* invrt_object, unsigned short amk_control){
    
    // Take Integer and Deconstruct into a structure to read.
    AMK_Control_Struct_t value = AMK_Control_2_AMK_Control_Struct(amk_control);

    // get the temporary status
    AMK_Status_Struct_t status_temp = AMK_Status_2_AMK_Status_Struct(invrt_object->actual_values.AMK_Status);

    // AMK startup as in documentation - adjust temp status to reflect new change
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

    // if there is an error reset - reset the error reset bits.
    if (value.AMK_bErrorReset == 1){
        status_temp.AMK_bError = 0;
        status_temp.AMK_bWarn = 0;
        invrt_object->actual_values.AMK_ErrorInfo = 0x000;
    }

    // Store new change 
    invrt_object->actual_values.AMK_Status = AMK_Status_Struct_2_AMK_Status(status_temp);
}

short calculate_rpm(INVRT_object_t* invrt_object) {

    // Motor and load constants used throughout the calculation
    float max_torque = 21;
    float torque_limit_positive = invrt_object->set_points.AMK_TorqueLimitPositive;
    float torque_limit_negative = invrt_object->set_points.AMK_TorqueLimitNegative;

    float rated_torque = 9.8;
    short max_mechanical_RPM = 20000.0;
    float J_motor = 2.74e-4;
    float J_load = 0.0387;
    float b = 0.002;
    float T_load = 0.0;
    float dt = 1.0e-3f;

    float J_total = J_motor + J_load;

    // Convert current and target RPM into angular velocity (rad/s)
    float RPM0 = invrt_object->actual_velocity;
    float omega = RPM0 * (2.0f * numbers::pi_v<float> / 60.0f);

    float TargetRPM = static_cast<float>(invrt_object->set_points.AMK_TargetVelocity);
    float omega_target = TargetRPM * (2.0f * numbers::pi_v<float> / 60.0f);

    // PI controller: compute torque demand from velocity error
    constexpr float Kp = 0.0018f;
    constexpr float Ki = 0.0008f;
    float omega_error = omega_target - omega;

    float T_motor_unclamped = Kp * omega_error + Ki * invrt_object->integral_error;

    float torque_limit_pos = (torque_limit_positive / max_torque) * rated_torque;
    float torque_limit_neg = (torque_limit_negative / max_torque) * rated_torque;

    // Anti-windup: stop accumulating integral error while torque is saturated,
    // otherwise integral_error keeps growing unboundedly while clamped and causes overshoot later
    bool would_saturate_high = (T_motor_unclamped > torque_limit_pos);
    bool would_saturate_low = (T_motor_unclamped < -torque_limit_neg);

    // Only integrate if NOT saturating (true anti-windup: freeze, don't correct after the fact)
    if (!would_saturate_high && !would_saturate_low) {
        invrt_object->integral_error += omega_error * dt;
    }

    // Limit integral's torque contribution to at most 50% of torque_limit_pos,
    // leaving the rest of the torque budget for proportional response to react quickly
    float max_integral_contribution = 0.30f * torque_limit_pos; // tightened from 0.5f
    float integral_limit = max_integral_contribution / Ki;
    if (invrt_object->integral_error > integral_limit) invrt_object->integral_error = integral_limit;
    if (invrt_object->integral_error < -integral_limit) invrt_object->integral_error = -integral_limit;

    // Final clamped torque output from the PI controller
    float T_motor = Kp * omega_error + Ki * invrt_object->integral_error;
    if (T_motor > torque_limit_pos) T_motor = torque_limit_pos;
    if (T_motor < -torque_limit_neg) T_motor = -torque_limit_neg;

    // Integrate motor dynamics forward one timestep to get the next angular velocity
    float T_friction = b * omega;
    float T_net = T_motor - T_load - T_friction;

    float alpha = (T_net / J_total);

    float omega_next = omega + alpha * dt;

    // Convert back to RPM and clamp to valid mechanical range
    float RPM_next_f = omega_next * (60.0f / (2.0f * numbers::pi_v<float>));

    if (RPM_next_f > max_mechanical_RPM) {
        RPM_next_f = max_mechanical_RPM;
    }
    else if (RPM_next_f < 0) {
        RPM_next_f = 0;
    }

    // Store updated velocity back into the inverter object and return it
    invrt_object->actual_velocity = RPM_next_f;

    return static_cast<short>(RPM_next_f);
}