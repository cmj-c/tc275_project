

/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << Start of version logging area >>                DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/

/* PRQA S 0777, 0779 EOF */ /* MD_MSR_Rule5.1, MD_MSR_Rule5.2 */

/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << End of version logging area >>                  DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/

#include "Rte_AppComRx.h"
#include "E2EPW_AppComRx_SG_Sig_Grp_0x300_SG_Sig_Grp_0x300_rx.h"
#include "Dem.h"
#include "ComFaultCdd.h"

boolean Get_ComFaultPreCond(void);

extern uint8 ComFaultCdd_KL30Vol_State;
extern void Crc_Fault_Check(boolean PreCond, uint32 E2E_State);
extern void Counter_Fault_Check(boolean PreCond, uint32 E2E_State);
/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << Start of include and declaration area >>        DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/


/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << End of include and declaration area >>          DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/


/**********************************************************************************************************************
 *
 * Used AUTOSAR Data Types
 *
 **********************************************************************************************************************
 *
 * Primitive Types:
 * ================
 * Sig_Test04_10: Integer in interval [0...255]
 * Sig_Test04_11: Integer in interval [0...255]
 * Sig_Test04_12: Integer in interval [0...255]
 * Sig_Test04_8: Integer in interval [0...255]
 * Sig_Test04_9: Integer in interval [0...255]
 * Sig_Test10_10: Integer in interval [0...255]
 * Sig_Test10_11: Integer in interval [0...255]
 * Sig_Test10_12: Integer in interval [0...255]
 * Sig_Test10_8: Integer in interval [0...255]
 * Sig_Test10_9: Integer in interval [0...255]
 *
 * Enumeration Types:
 * ==================
 * Sig_Test04_1: Enumeration of integer in interval [0...255] with enumerators
 *   Cx0_OFF0x12 (0U)
 *   Cx1_ON (1U)
 *   Cx2_Reserve (2U)
 * Sig_Test04_2: Enumeration of integer in interval [0...255] with enumerators
 *   Cx0_OFF0x12 (0U)
 *   Cx1_ON (1U)
 *   Cx2_Reserve (2U)
 * Sig_Test10_1: Enumeration of integer in interval [0...255] with enumerators
 *   Cx0_OFF (0U)
 *   Cx1_ON (1U)
 *   Cx2_Reserve (2U)
 * Sig_Test10_2: Enumeration of integer in interval [0...255] with enumerators
 *   Cx0_OFF0x12 (0U)
 *   Cx1_ON (1U)
 *   Cx2_Reserve (2U)
 *
 * Record Types:
 * =============
 * SG_Sig_Grp_0x126: Record with elements
 *   Sig_Test04_1 of type Sig_Test04_1
 *   Sig_Test04_2 of type Sig_Test04_2
 *   Sig_Test04_3 of type Sig_Test04_8
 *   Sig_Test04_4 of type Sig_Test04_9
 *   Sig_Test04_5 of type Sig_Test04_10
 *   Sig_Test04_6 of type Sig_Test04_11
 *   Sig_Test04_7 of type Sig_Test04_12
 * SG_Sig_Grp_0x128: Record with elements
 *   Sig_Test10_1 of type Sig_Test10_1
 *   Sig_Test10_2 of type Sig_Test10_2
 *   Sig_Test10_3 of type Sig_Test10_8
 *   Sig_Test10_4 of type Sig_Test10_9
 *   Sig_Test10_5 of type Sig_Test10_10
 *   Sig_Test10_6 of type Sig_Test10_11
 *   Sig_Test10_7 of type Sig_Test10_12
 *
 *********************************************************************************************************************/


#define AppComRx_START_SEC_CODE
#include "AppComRx_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */


  boolean MegLost_State_0x300 = 0;
  boolean MegLost_State_0x301 = 0;

  uint8 Crc_Wrong_Cnt_0x300 = 0;
  uint8 Counter_Wrong_Cnt_0x300 = 0;

  SG_Sig_Grp_0x300 SG_Sig_Grp_0x300_AppComRx_E2E = {0};
/**********************************************************************************************************************
 *
 * Runnable Entity Name: AppComRx_Init
 *
 *---------------------------------------------------------------------------------------------------------------------
 *
 * Executed once after the RTE is started
 *
 *********************************************************************************************************************/
/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << Start of documentation area >>                  DO NOT CHANGE THIS COMMENT!
 * Symbol: AppComRx_Init_doc
 *********************************************************************************************************************/


/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << End of documentation area >>                    DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/

FUNC(void, AppComRx_CODE) AppComRx_Init(void) /* PRQA S 0624, 3206 */ /* MD_Rte_0624, MD_Rte_3206 */
{
/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << Start of runnable implementation >>             DO NOT CHANGE THIS COMMENT!
 * Symbol: AppComRx_Init
 *********************************************************************************************************************/
  E2EPW_ReadInit_SG_Sig_Grp_0x300_SG_Sig_Grp_0x300();

/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << End of runnable implementation >>               DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/
}

/**********************************************************************************************************************
 *
 * Runnable Entity Name: AppComRx_MainFunction
 *
 *---------------------------------------------------------------------------------------------------------------------
 *
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 10ms
 *
 **********************************************************************************************************************
 *
 * Input Interfaces:
 * =================
 *   Explicit S/R API:
 *   -----------------
 *   Std_ReturnType Rte_Read_SG_Sig_Grp_0x126_SG_Sig_Grp_0x126(SG_Sig_Grp_0x126 *data)
 *   Std_ReturnType Rte_Read_SG_Sig_Grp_0x128_SG_Sig_Grp_0x128(SG_Sig_Grp_0x128 *data)
 *
 * Output Interfaces:
 * ==================
 *   Explicit S/R API:
 *   -----------------
 *   Std_ReturnType Rte_Write_SG_Sig_Grp_0x126_AppSR_S_SG_Sig_Grp_0x126(const SG_Sig_Grp_0x126 *data)
 *   Std_ReturnType Rte_Write_SG_Sig_Grp_0x128_AppSR_S_SG_Sig_Grp_0x128(const SG_Sig_Grp_0x128 *data)
 *
 *********************************************************************************************************************/
/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << Start of documentation area >>                  DO NOT CHANGE THIS COMMENT!
 * Symbol: AppComRx_MainFunction_doc
 *********************************************************************************************************************/


/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << End of documentation area >>                    DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/

FUNC(void, AppComRx_CODE) AppComRx_MainFunction(void) /* PRQA S 0624, 3206 */ /* MD_Rte_0624, MD_Rte_3206 */
{
/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << Start of runnable implementation >>             DO NOT CHANGE THIS COMMENT!
 * Symbol: AppComRx_MainFunction
 *********************************************************************************************************************/
  SG_Sig_Grp_0x302 SG_Sig_Grp_0x302_AppComRx;
  SG_Sig_Grp_0x300 SG_Sig_Grp_0x300_AppComRx;
  SG_Sig_Grp_0x301 SG_Sig_Grp_0x301_AppComRx;
  SG_Sig_Grp_0x300 SG_Sig_Grp_0x300_AppComRx_E2E_Temp;
  uint32 E2E_State_0x300;

  boolean ComFaultPreCond;
  ComFaultPreCond = Get_ComFaultPreCond();

  Rte_Read_SG_Sig_Grp_0x302_SG_Sig_Grp_0x302(&SG_Sig_Grp_0x302_AppComRx);

  Rte_Write_SG_Sig_Grp_0x302_SR_S_SG_Sig_Grp_0x302(&SG_Sig_Grp_0x302_AppComRx);


  E2E_State_0x300 = E2EPW_Read_SG_Sig_Grp_0x300_SG_Sig_Grp_0x300(&SG_Sig_Grp_0x300_AppComRx_E2E_Temp);

  MegLost_State_0x300 = ((Rte_Read_SG_Sig_Grp_0x300_SG_Sig_Grp_0x300(&SG_Sig_Grp_0x300_AppComRx) >> 6) & 0x01);
  MegLost_State_0x301 = ((Rte_Read_SG_Sig_Grp_0x301_SG_Sig_Grp_0x301(&SG_Sig_Grp_0x301_AppComRx) >> 6) & 0x01);
  

//for test github update
  /* used for app */
  if((((E2E_State_0x300 >> 24) & 0x006F) != E2E_P01STATUS_WRONGCRC) && (((E2E_State_0x300 >> 24) & 0x006F) != E2E_P01STATUS_NONEWDATA))
  {
    SG_Sig_Grp_0x300_AppComRx_E2E = SG_Sig_Grp_0x300_AppComRx_E2E_Temp;
  }
  else
  {
    /*E2E_P01STATUS_OK, E2E_P01STATUS_SYNC, E2E_P01STATUS_REPEATED, E2E_P01STATUS_OKSOMELOST, E2E_P01STATUS_WRONGSEQUENCE锛� E2E_P01STATUS_INITIAL*/
    /* remain old message data */
  }

  
  Crc_Fault_Check(ComFaultPreCond, ((E2E_State_0x300 >> 24) & 0x006F));
  Counter_Fault_Check(ComFaultPreCond, ((E2E_State_0x300 >> 24) & 0x006F));

/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << End of runnable implementation >>               DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/
}



void Crc_Fault_Check(boolean PreCond, uint32 E2E_State)
{
	if(PreCond == 1) /* Comfault precondition Pass */
	{
	  /* used for crc fault */
	  if(E2E_State == E2E_P01STATUS_WRONGCRC)
	  {
		/* trigger crc fault */
		Crc_Wrong_Cnt_0x300++;
		if(Crc_Wrong_Cnt_0x300 >= 5)
		{
		  Crc_Wrong_Cnt_0x300 = 5;
		  Dem_SetEventStatus(DemConf_DemEventParameter_DTC_0x402001, DEM_EVENT_STATUS_FAILED);
		  /* Record crc Dtc */
		}
		else
		{
		  /* under crc fault */
		}
	  }
	  else
	  {
		  /* Do Nothing */
	  }

	}
	else
	{
		/* Do Nothing */
	}

	if((E2E_State == E2E_P01STATUS_SYNC) || (E2E_State == E2E_P01STATUS_REPEATED) || (E2E_State == E2E_P01STATUS_OKSOMELOST)|| (E2E_State == E2E_P01STATUS_WRONGSEQUENCE) || (E2E_State == E2E_P01STATUS_OK))
	{
		/* restore crc */
		Dem_SetEventStatus(DemConf_DemEventParameter_DTC_0x402001, DEM_EVENT_STATUS_PASSED);
		Crc_Wrong_Cnt_0x300 = 0;
	}
	else
	{
	    /*E2E_P01STATUS_NONEWDATA, E2E_P01STATUS_INITIAL*/
		/* Do Nothing */
	}

}

void Counter_Fault_Check(boolean PreCond, uint32 E2E_State)
{
	if(PreCond == 1)
	{
	  /* used for counter fault */
	  if((E2E_State == E2E_P01STATUS_WRONGSEQUENCE) || (E2E_State == E2E_P01STATUS_REPEATED))
	  {
		/* trigger counter fault */
		Counter_Wrong_Cnt_0x300++;
		if(Counter_Wrong_Cnt_0x300 >= 10)
		{
		  Dem_SetEventStatus(DemConf_DemEventParameter_DTC_0x402002, DEM_EVENT_STATUS_FAILED);
		  Counter_Wrong_Cnt_0x300 = 10;
		  /* Record counter Dtc */
		}
		else
		{
		  /* under counter fault */
		}
	  }
	  else
	  {
		  /* Do Nothing */
	  }
	}
	else
	{
		/* Do Nothing */
	}

	if((E2E_State == E2E_P01STATUS_OK) || (E2E_State == E2E_P01STATUS_OKSOMELOST) || (E2E_State == E2E_P01STATUS_SYNC))
	{
	    /* restore counter fault */
	   Dem_SetEventStatus(DemConf_DemEventParameter_DTC_0x402002, DEM_EVENT_STATUS_PASSED);
	   Counter_Wrong_Cnt_0x300 = 0;
	}
    else
	{
	   /* Do nothing*/
	   /*E2E_P01STATUS_NONEWDATA, E2E_P01STATUS_WRONGCRC, E2E_P01STATUS_INITIAL*/
	}

}

boolean Get_ComFaultPreCond(void)
{
	boolean ComFaultPreCond;
	boolean KL30NormalState;

	if(ComFaultCdd_KL30Vol_State == KL30VOL_STATE_NORMAL)
	{
		KL30NormalState = 1; /* Comfault precondition Pass */
	}
	else
	{
		KL30NormalState = 0; /* Comfault precondition fail */
	}

	ComFaultPreCond = KL30NormalState;

	return ComFaultPreCond;
}

#define AppComRx_STOP_SEC_CODE
#include "AppComRx_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */


/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << Start of function definition area >>            DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/


/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << End of function definition area >>              DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/


/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << Start of removed code area >>                   DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/


/**********************************************************************************************************************
 * DO NOT CHANGE THIS COMMENT!           << End of removed code area >>                     DO NOT CHANGE THIS COMMENT!
 *********************************************************************************************************************/

/**********************************************************************************************************************
 MISRA 2012 violations and justifications
 *********************************************************************************************************************/

/* module specific MISRA deviations:
   MD_Rte_0624:  MISRA rule: Rule8.3
     Reason:     This MISRA violation is a consequence from the RTE requirements [SWS_Rte_01007] [SWS_Rte_01150].
                 The typedefs are never used in the same context.
     Risk:       No functional risk. Only a cast to uint8* is performed.
     Prevention: Not required.

   MD_Rte_3206:  MISRA rule: Rule2.7
     Reason:     The parameter are not used by the code in all possible code variants.
     Risk:       No functional risk.
     Prevention: Not required.

*/
