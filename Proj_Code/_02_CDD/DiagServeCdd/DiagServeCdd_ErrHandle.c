#include "DiagServeCdd_ErrHandle.h"
#include "Dio.h"

Std_ReturnType Err_Handle_DataEle_Button1State(uint8 * Data) /* PRQA S 1505, 3206, 3673 */ /* MD_MSR_Rule8.7, MD_Rte_3206, MD_Rte_Qac */
{
    Std_ReturnType ret = E_OK; /* PRQA S 2981 */ /* MD_MSR_RetVal */

    if(Dio_ReadChannel(DioConf_DioChannel_Button1) == STD_HIGH)
    {
        Data[0] = 0x00;
        /* Release */
    }
    else
    {
        Data[0] = 0x01;
        /* Push */
    }

    return ret;
}