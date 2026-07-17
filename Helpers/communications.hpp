#pragma once
#include <cmath>
// Note - as the dataypes don't allow for bitwise allocation, I am using short for structs after converstion.

// Note - write as in Most Significant bits to the left to right . ie bit index no. 15.
// Will have to do the flip for sending. - By byte-order little endianness.

// Struct for AMK Control Word
struct AMK_Control_Struct_t{
    bool AMK_bReserve_1[8];
    bool AMK_bInverterOn;
    bool AMK_bDcOn;
    bool AMK_bEnable;    
    bool AMK_bErrorReset;
    bool AMK_bReserve_2[4];
} AMK_Control_Struct;

// Function to conver AMK Control struct to unsigned short (2 bytes)
unsigned short AMK_Control_Struct_2_AMK_Control(AMK_Control_Struct_t control_2_convert);

// Struct for Setpoints data telegram
struct AMK_SetPoints_t{             
    unsigned short AMK_Control;
    short AMK_TargetVelocity;
    short TorqueLimitPositiv;
    short TorqueLimitNegative;
} AMK_SetPoints; 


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
} AMK_Status_Struct;

// Function to conver Amk Status struct to unsigned short (2 bytes)
unsigned short AMK_Status_Struct_2_AMK_Status(AMK_Status_Struct_t status_2_convert);

// Struct for modified AMK values data telegram
struct AMK_ActualValues_t{             
    unsigned short AMK_Status;
    short AMK_ActualVelocity;
    short AMK_TempInverter;
    short AMK_ErrorInfo;
} AMK_ActualValues; 

