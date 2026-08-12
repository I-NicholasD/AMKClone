
/*
Purpose: To define all structs and functions for dealing with AMK datagrams
*/
#include "communications.hpp"

unsigned short SwapEndianness(unsigned short value) {
    // Byte Wise swap the short (2 byte) value
    return (value >> 8) | (value << 8);
}

unsigned short AMK_Control_Struct_2_AMK_Control(AMK_Control_Struct_t control_2_convert){
    unsigned short control_word = 0;

    // For each bit create a singular short by adding 2 to power of position.

    if (control_2_convert.AMK_bInverterOn){
        control_word += static_cast<int>(std::pow(2, 8));
    }

    if (control_2_convert.AMK_bDcOn){
        control_word += static_cast<int>(std::pow(2, 9));
    }

    if (control_2_convert.AMK_bEnable){
        control_word += static_cast<int>(std::pow(2, 10));
    }

    if (control_2_convert.AMK_bErrorReset){
        control_word += static_cast<int>(std::pow(2, 11));
    }

    // swap endianness
    control_word = SwapEndianness(control_word);

    return control_word;
}

AMK_Control_Struct_t AMK_Control_2_AMK_Control_Struct(unsigned short short_2_convert){
    AMK_Control_Struct_t new_struct{};

    // swap endianess
    short_2_convert = SwapEndianness(short_2_convert);

    // bitmask out the number of that position in the short and then set it as the bit
    new_struct.AMK_bInverterOn = (short_2_convert & static_cast<int>(std::pow(2, 8)))  != 0;
    new_struct.AMK_bDcOn       = (short_2_convert & static_cast<int>(std::pow(2, 9)))  != 0;
    new_struct.AMK_bEnable     = (short_2_convert & static_cast<int>(std::pow(2, 10))) != 0;
    new_struct.AMK_bErrorReset = (short_2_convert & static_cast<int>(std::pow(2, 11))) != 0;

    return new_struct;
}


unsigned short AMK_Status_Struct_2_AMK_Status(AMK_Status_Struct_t status_2_convert){
    unsigned short status_word = 0;

    // For each bit create a singular short by adding 2 to power of position.

    if (status_2_convert.AMK_bSystemReady){
        status_word += static_cast<int>(std::pow(2, 8));
    }

    if (status_2_convert.AMK_bError){
        status_word += static_cast<int>(std::pow(2, 9));
    }

    if (status_2_convert.AMK_bWarn){
        status_word += static_cast<int>(std::pow(2, 10));
    }

    if (status_2_convert.AMK_bQuitDcOn){
        status_word += static_cast<int>(std::pow(2, 11));
    }

    if (status_2_convert.AMK_bDcOn){
        status_word += static_cast<int>(std::pow(2, 12));
    }

    if (status_2_convert.AMK_bQuitInverterOn){
        status_word += static_cast<int>(std::pow(2, 13));
    }

    if (status_2_convert.AMK_bInverterOn){
        status_word += static_cast<int>(std::pow(2, 14));
    }

    if (status_2_convert.AMK_bDerating){
        status_word += static_cast<int>(std::pow(2, 15));
    }

     // swap endianess
    status_word = SwapEndianness(status_word);

    return status_word;
}

AMK_Status_Struct_t AMK_Status_2_AMK_Status_Struct(unsigned short short_2_convert){
    AMK_Status_Struct_t new_struct{};

    // swap endianness
    short_2_convert = SwapEndianness(short_2_convert);

    // bitmask out the number of that position in the short and then set it as the bit
    new_struct.AMK_bSystemReady    = (short_2_convert & static_cast<int>(std::pow(2, 8)))  != 0;
    new_struct.AMK_bError          = (short_2_convert & static_cast<int>(std::pow(2, 9)))  != 0;
    new_struct.AMK_bWarn           = (short_2_convert & static_cast<int>(std::pow(2, 10))) != 0;
    new_struct.AMK_bQuitDcOn       = (short_2_convert & static_cast<int>(std::pow(2, 11))) != 0;
    new_struct.AMK_bDcOn           = (short_2_convert & static_cast<int>(std::pow(2, 12))) != 0;
    new_struct.AMK_bQuitInverterOn = (short_2_convert & static_cast<int>(std::pow(2, 13))) != 0;
    new_struct.AMK_bInverterOn     = (short_2_convert & static_cast<int>(std::pow(2, 14))) != 0;
    new_struct.AMK_bDerating       = (short_2_convert & static_cast<int>(std::pow(2, 15))) != 0;

    return new_struct;
}