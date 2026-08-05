#include "communications.hpp"

AMK_Control_Struct_t AMK_Control_Struct;
AMK_SetPoints_t AMK_SetPoints;
AMK_Status_Struct_t AMK_Status_Struct;
AMK_ActualValues_t AMK_ActualValues;


int COMMCYCLE = 1000;

unsigned short AMK_Control_Struct_2_AMK_Control(AMK_Control_Struct_t control_2_convert){
    unsigned short control_word = 0;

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

    return control_word;
}


unsigned short AMK_Status_Struct_2_AMK_Status(AMK_Status_Struct_t status_2_convert){
    unsigned short status_word = 0;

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

    return status_word;
}
