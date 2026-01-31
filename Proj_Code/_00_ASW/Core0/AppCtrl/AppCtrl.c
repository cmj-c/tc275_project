/*
 * AppCtrl.c
 *
 *  Created on: 2023��8��8��
 *      Author: Administrator
 */


/*
 * AppCtrl.c
 *
 *  Created on: 2023��5��17��
 *      Author: Administrator
 */


#include "Rte_AppCtrl.h"
#include "IfxStm_reg.h"
#include "CanIf.h"
#include "WakeUpCdd.h"
#include "Dem.h"

#include "AdcCdd.h"
#include "ComFaultCdd.h"

#include "NvM.h"
#include "AppNvmCallback.h"

#define AppCtrl_START_SEC_CODE
#include "AppCtrl_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */


uint16 E_Sig_0x302_Used_1_LAST = 0;

PduInfoType INTER_DATA;
uint8 MEG_DATA[8] = {0};

uint8 NvMDID1122Write = 0x10;
uint8 NvM_Test_Val = 0;

extern uint8 ComFaultCdd_KL30Vol_State;
extern uint8 ComFaultCdd_KL15_State;
extern boolean MegLost_State_0x300;
extern boolean MegLost_State_0x301;
extern float ADC_KL30_PhyVal;

void CanInter_Transmit(void);
void Nvm_Test(void);
void Dem_Serve(void);
void Event_Message_Trigger(void);
void Bswm_Meg_Dm_Precond_Check(void);



FUNC(void, AppCtrl_CODE) AppCtrl_Init(void)
{
	INTER_DATA.SduDataPtr = &MEG_DATA[0];
	INTER_DATA.SduLength = 8;
	
	Rte_Call_App_Dem_SetOperationCycle_SetOperationCycleState(DEM_CYCLE_STATE_START);

	AdcCdd_Init();
	ComFaultCdd_Init();
}

FUNC(void, AppCtrl_CODE) AppCtrl_MainFunction(void)
{
	SG_Sig_Grp_0x216 SG_Sig_Grp_0x216_AppCtrl = {0};

	Event_Message_Trigger();

	Dem_Serve();

	CanInter_Transmit();
	
	Bswm_Meg_Dm_Precond_Check();

	ComFaultCdd_Mainfunction();

	Nvm_Test();

	WakeUpCdd_MainFunction();
	
	AdcCdd_Mainfunction();


	SG_Sig_Grp_0x216_AppCtrl.F_Mes_Lost_Error = (MegLost_State_0x300 & 0x01);
	SG_Sig_Grp_0x216_AppCtrl.F_Mes_Lost_Error = SG_Sig_Grp_0x216_AppCtrl.F_Mes_Lost_Error | ((MegLost_State_0x301 & 0x01) << 1);

	Rte_Write_SG_Sig_Grp_0x216_SR_R_SG_Sig_Grp_0x216(&SG_Sig_Grp_0x216_AppCtrl);
}

void CanInter_Transmit(void)
{
	CanIf_Transmit(CanIfTxPduHnd_INTER_SEND_oDBCNetWork_INTER1_c4764d88_Tx, &INTER_DATA);
}

void ADC_AN0_Notification(void)
{

}

void Nvm_Test(void)
{
	if(NvM_Test_Val == 1)
	{
		NvM_WriteBlock(NvMConf_NvMBlockDescriptor_NvMBlock_DID1122, &NvMDID1122Write);
		NvM_Test_Val = 0;
	}
	else if(NvM_Test_Val == 2)
	{
		NvM_ReadBlock(NvMConf_NvMBlockDescriptor_NvMBlock_DID1122, &Ram_DID1122);
		NvM_Test_Val = 0;
	}
}


void Event_Message_Trigger(void)
{
	boolean Meg_Trigger_State = 0;
	SG_Sig_Grp_0x302 SG_Sig_Grp_0x302_AppCtrl = {0};

	Rte_Read_SG_Sig_Grp_0x302_SR_S_SG_Sig_Grp_0x302(&SG_Sig_Grp_0x302_AppCtrl);

	
	if(SG_Sig_Grp_0x302_AppCtrl.E_Sig_0x302_Used_1 != E_Sig_0x302_Used_1_LAST)
	{
		Meg_Trigger_State = 1;
		E_Sig_0x302_Used_1_LAST = SG_Sig_Grp_0x302_AppCtrl.E_Sig_0x302_Used_1;
	}
	else
	{
		Meg_Trigger_State = 0;
	}

	Rte_Write_Meg_Trigger_State_0x214_SR_S_Meg_Trigger_State(Meg_Trigger_State);
}


void Dem_Serve(void)
{
	if(MegLost_State_0x301 == 1)
	{
		/* 0x301 */
		Rte_Call_DiagnosticMonitor_0x401001_SetEventStatus(DEM_EVENT_STATUS_FAILED);
	}
	else
	{
		Rte_Call_DiagnosticMonitor_0x401001_SetEventStatus(DEM_EVENT_STATUS_PASSED);
	}

	if(MegLost_State_0x300 == 1)
	{
		/* 0x300 */
		Rte_Call_DiagnosticMonitor_0x401003_SetEventStatus(DEM_EVENT_STATUS_FAILED);
	}
	else
	{
		Rte_Call_DiagnosticMonitor_0x401003_SetEventStatus(DEM_EVENT_STATUS_PASSED);
	}

	if(ADC_KL30_PhyVal < 10.5)
	{
		Dem_SetEventStatus(DemConf_DemEventParameter_DTC_0xc02288, DEM_EVENT_STATUS_FAILED);
	}
	else
	{
		Dem_SetEventStatus(DemConf_DemEventParameter_DTC_0xc02288, DEM_EVENT_STATUS_PASSED);
	}

	if(ADC_KL30_PhyVal > 14.5)
	{
		Rte_Call_DiagnosticMonitor_0xC02287_SetEventStatus(DEM_EVENT_STATUS_FAILED);
	}
	else
	{
		Rte_Call_DiagnosticMonitor_0xC02287_SetEventStatus(DEM_EVENT_STATUS_PASSED);
	}


}

void Bswm_Meg_Dm_Precond_Check(void)
{
	boolean ComfaultCdd_PreCond = 0;
	boolean ComfaultCdd_PreCondWithKL15 = 0;
		/* 0x300 deadline monitor */
	if(ComFaultCdd_KL30Vol_State == KL30VOL_STATE_NORMAL)
	{
		ComfaultCdd_PreCond = 1; /* Comfault precondition Pass */
	}
	else
	{
		ComfaultCdd_PreCond = 0; /* Comfault precondition fail */
	}
	Rte_Write_BswM_SRI_BswM_MSI_ModeDecl_ComFault_State_BswM_MDGP_ModeDecl_ComFault_State_requestedMode(ComfaultCdd_PreCond);

	/* 0x301 deadline monitor */
	if((ComFaultCdd_KL30Vol_State == KL30VOL_STATE_NORMAL) && (ComFaultCdd_KL15_State == COMFAULTCDD_KL15_DELAY_ON))
	{
		ComfaultCdd_PreCondWithKL15 = 1; /* Comfault precondition Pass */
	}
	else
	{
		ComfaultCdd_PreCondWithKL15 = 0; /* Comfault precondition fail */
	}

	Rte_Write_BswM_SRI_BswM_MSI_ModeDecl_ComFault_State_WithKL15_BswM_MDGP_ModeDecl_ComFault_State_WithKL15_requestedMode(ComfaultCdd_PreCondWithKL15);
}

#define AppCtrl_STOP_SEC_CODE
#include "AppCtrl_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */


