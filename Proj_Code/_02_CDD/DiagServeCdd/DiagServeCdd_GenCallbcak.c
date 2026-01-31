#include "Dcm.h"
#include "AdcCdd.h"
#include "Rte_DiagServeCdd.h"

Std_ReturnType Dcm_SupplierNotification_UDS10(uint8 SID, P2CONST(uint8, AUTOMATIC, DCM_VAR_NOINIT) RequestData, uint16 DataSize, uint8 ReqType, uint16 SourceAddress, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_VAR_NOINIT) ErrorCode);
Std_ReturnType Dcm_SupplierNotification_UDS28(uint8 SID, P2CONST(uint8, AUTOMATIC, DCM_VAR_NOINIT) RequestData, uint16 DataSize, uint8 ReqType, uint16 SourceAddress, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_VAR_NOINIT) ErrorCode);


FUNC(void, DCM_CALLOUT_CODE) Dcm_10Serve_SessioncChange(Dcm_SesCtrlType formerState, Dcm_SesCtrlType newState)
{

}

FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_ManufacturerNotification(uint8 SID, P2CONST(uint8, AUTOMATIC, DCM_VAR_NOINIT) RequestData, uint16 DataSize, uint8 ReqType, uint16 SourceAddress, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_VAR_NOINIT) ErrorCode)
{
    Std_ReturnType ret_val = E_OK;

    return ret_val;
}

FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_ManufacturerConfirmation(uint8 SID, uint8 ReqType, uint16 SourceAddress, Dcm_ConfirmationStatusType ConfirmationStatus)
{
    Std_ReturnType ret_val = E_OK;

    return ret_val;
}

FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_SupplierNotification(uint8 SID, P2CONST(uint8, AUTOMATIC, DCM_VAR_NOINIT) RequestData, uint16 DataSize, uint8 ReqType, uint16 SourceAddress, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_VAR_NOINIT) ErrorCode)
{
    Std_ReturnType ret_val = E_OK;
    Dcm_SesCtrlType Current_SesCtrlType;

    /* UDS 10 server process*/
    if(SID == 0x10)
    {
        ret_val = Dcm_SupplierNotification_UDS10(SID, RequestData, DataSize, ReqType, SourceAddress, ErrorCode);
    }
    
    /* UDS 28 server process*/
    if(SID == 0x28)
    {
        ret_val = Dcm_SupplierNotification_UDS28(SID, RequestData, DataSize, ReqType, SourceAddress, ErrorCode);
    }



    return ret_val;
}

FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_SupplierConfirmation(uint8 SID, uint8 ReqType, uint16 SourceAddress, Dcm_ConfirmationStatusType ConfirmationStatus)
{
    Std_ReturnType ret_val = E_OK;

    return ret_val;
}



Std_ReturnType Dcm_SupplierNotification_UDS10(uint8 SID, P2CONST(uint8, AUTOMATIC, DCM_VAR_NOINIT) RequestData, uint16 DataSize, uint8 ReqType, uint16 SourceAddress, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_VAR_NOINIT) ErrorCode)
{
    Std_ReturnType ret_val = E_OK;
    Dcm_SesCtrlType Current_SesCtrlType;

    /* 10 Serve process */
    Dcm_GetSesCtrlType(&Current_SesCtrlType);
    if(DataSize == 1)
    {
        if((RequestData[0] == 0x01) || (RequestData[0] == 0x02) || (RequestData[0] == 0x03))
        {
            if(RequestData[0] == 0x02)
            {
                if(Current_SesCtrlType == 0x03)
                {
                    if((ADC_KL30_PhyVal >= 10.5) && (ADC_KL30_PhyVal <= 14.5))
                    {
                        /* Do Nothing */
                    }
                    else
                    {
                        /* NRC 22 */
                        *ErrorCode = 0x22;
                        ret_val = E_NOT_OK;
                    }
                }
                else
                {
                    /* NRC 7E */
                    *ErrorCode = 0x7E;
                    ret_val = E_NOT_OK;
                }

            }
        }
        else
        {
            /* NRC 12 */
            *ErrorCode = 0x12;
            ret_val = E_NOT_OK;
        }
    }
    else
    {
        /* NRC 13 */
        *ErrorCode = 0x13;
        ret_val = E_NOT_OK;
    }

    return ret_val;
}



Std_ReturnType Dcm_SupplierNotification_UDS28(uint8 SID, P2CONST(uint8, AUTOMATIC, DCM_VAR_NOINIT) RequestData, uint16 DataSize, uint8 ReqType, uint16 SourceAddress, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_VAR_NOINIT) ErrorCode)
{
    Std_ReturnType ret_val = E_OK;
    Dcm_SesCtrlType Current_SesCtrlType;
    SG_Sig_Grp_0x302 SG_Sig_Grp_0x302_Data;
    float32 Vehicle_Speed;

    /* 28 Serve process */
    if(DataSize == 2)
    {
        if((RequestData[0] == 0x00) || (RequestData[0] == 0x03))
        {
            /* NRC 22 */
            Rte_Read_SG_Sig_Grp_0x302_SR_R_SG_Sig_Grp_0x302(&SG_Sig_Grp_0x302_Data);
            Vehicle_Speed = SG_Sig_Grp_0x302_Data.Vehicle_Speed * 0.1;

            if(Vehicle_Speed <= 5)
            {
                if((RequestData[1] != 0x01) && (RequestData[1] != 0x02) && (RequestData[1] != 0x03))
                {
                    /* NRC 31 */
                    *ErrorCode = 0x31;
                    ret_val = E_NOT_OK;
                }
                else
                {
                    /* No NRC*/
                }
            }
            else
            {
                /* NRC 22 */
                *ErrorCode = 0x22;
                ret_val = E_NOT_OK;
            }

        }
        else
        {
            /* NRC 12 */
            *ErrorCode = 0x12;
            ret_val = E_NOT_OK;
        }
    }
    else
    {
        /* NRC 13 */
        *ErrorCode = 0x13;
        ret_val = E_NOT_OK;
    }

    return ret_val;
}
