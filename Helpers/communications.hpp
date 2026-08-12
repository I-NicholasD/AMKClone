#include "../common.hpp"
#pragma once

/**
 * @brief Function to inverse the endianness by byte (replicating what kinda occurs in the actual system due to AMK's reading)
 * @param value - the short to by byte swapped.
 * @return short that is a swapped
 */
unsigned short SwapEndianness(unsigned short value);

/**
 * @brief Struct for the AMK Control Word
 */
struct AMK_Control_Struct_t{
    bool AMK_bReserve_1[8];
    bool AMK_bInverterOn;
    bool AMK_bDcOn;
    bool AMK_bEnable;    
    bool AMK_bErrorReset;
    bool AMK_bReserve_2[4];
};
extern AMK_Control_Struct_t AMK_Control_Struct;

/**
 * @brief Function to convert AMK Control struct to unsigned short (2 bytes)
 * @param control_2_convert a control struct to turn into a short
 * @return short - the converted short
 */
unsigned short AMK_Control_Struct_2_AMK_Control(AMK_Control_Struct_t control_2_convert);

/**
 * @brief Function to convert  unsigned short (2 bytes) to an AMK Control struct
 * @param short_2_convert a short to convert into a struct
 * @return AMK_Control_Struct_t - the control struct that the short represents
 */
AMK_Control_Struct_t AMK_Control_2_AMK_Control_Struct(unsigned short short_2_convert);

/**
 * @brief Struct for the AMK Setpoints datagram
 */
struct AMK_SetPoints_t{             
    unsigned short AMK_Control;
    short AMK_TargetVelocity;
    short AMK_TorqueLimitPositive;
    short AMK_TorqueLimitNegative;
};
extern AMK_SetPoints_t AMK_SetPoints;

/**
 * @brief Struct for the AMK Status Word
 */
struct AMK_Status_Struct_t{
    bool AMK_bReserve[8];
    bool AMK_bSystemReady;
    bool AMK_bError;
    bool AMK_bWarn;
    bool AMK_bQuitDcOn;
    bool AMK_bDcOn;
    bool AMK_bQuitInverterOn;
    bool AMK_bInverterOn;
    bool AMK_bDerating;
};
extern AMK_Status_Struct_t AMK_Status_Struct;

/**
 * @brief Function to convert AMK status struct to unsigned short (2 bytes)
 * @param status_2_convert a status struct to turn into a short
 * @return short - the converted short
 */
unsigned short AMK_Status_Struct_2_AMK_Status(AMK_Status_Struct_t status_2_convert);


/**
 * @brief Function to convert unsigned short (2 bytes) to an AMK status struct
 * @param short_2_convert a short to convert into a struct
 * @return AMK_status_Struct_t - the control struct that the short represents
 */
AMK_Status_Struct_t AMK_Status_2_AMK_Status_Struct(unsigned short short_2_convert);

/**
 * @brief Struct for the modified AMK actualvalues datagram
 */
struct AMK_ActualValues_t{             
    unsigned short AMK_Status;
    short AMK_ActualVelocity;
    // TEMPERATURE IS A FUTURE ADDITION.
    //short AMK_TempInverter;
    short AMK_ErrorInfo;
    short Reserve;
};
extern AMK_ActualValues_t AMK_ActualValues;

