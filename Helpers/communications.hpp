#pragma once
#include <cmath>

unsigned short SwapEndianness(unsigned short value);

// Struct for AMK Control Word
struct AMK_Control_Struct_t{
    bool AMK_bReserve_1[8];
    bool AMK_bInverterOn;
    bool AMK_bDcOn;
    bool AMK_bEnable;    
    bool AMK_bErrorReset;
    bool AMK_bReserve_2[4];
};
extern AMK_Control_Struct_t AMK_Control_Struct;

// Function to convert AMK Control struct to unsigned short (2 bytes)
unsigned short AMK_Control_Struct_2_AMK_Control(AMK_Control_Struct_t control_2_convert);

// Function to convert unsigned short to AMK_Control
AMK_Control_Struct_t AMK_Control_2_AMK_Control_Struct(unsigned short short_2_convert);

// Struct for Setpoints data telegram
struct AMK_SetPoints_t{             
    unsigned short AMK_Control;
    short AMK_TargetVelocity;
    short AMK_TorqueLimitPositive;
    short AMK_TorqueLimitNegative;
};
extern AMK_SetPoints_t AMK_SetPoints;

// Struct for AMK Status Word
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

// Function to convert AMK Status struct to unsigned short (2 bytes)
unsigned short AMK_Status_Struct_2_AMK_Status(AMK_Status_Struct_t status_2_convert);

// Function to convert an unsigned short to an AMK Status 
AMK_Status_Struct_t AMK_Status_2_AMK_Status_Struct(unsigned short short_2_convert);

// Struct for modified AMK values data telegram
struct AMK_ActualValues_t{             
    unsigned short AMK_Status;
    short AMK_ActualVelocity;
    // TEMPERATURE IS A FUTURE ADDITION.
    //short AMK_TempInverter;
    short AMK_ErrorInfo;
    short Reserve;
};
extern AMK_ActualValues_t AMK_ActualValues;

