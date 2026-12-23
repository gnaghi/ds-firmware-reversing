/* nioufw: NitroSDK 3.2 ctrdg_sp.c with CTRDG_Init reduced to the firmware's older version. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - CTRDG
  File:     ctrdg_sp.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: ctrdg_sp.c,v $
  Revision 1.24  2006/07/20 13:19:34  okubata_ryoma
  ���łɑ���lock_id��ARM7��Lock���Ă���ꍇ��TryLock�Ɏ��s���Ȃ��悤�ɕύX

  Revision 1.23  2006/05/01 06:04:55  yada
  avoid warning

  Revision 1.22  2006/04/28 11:04:09  yada
  add about PHI Clock setting

  Revision 1.21  2006/01/18 02:11:20  kitase_hirotake
  do-indent

  Revision 1.20  2006/01/13 00:17:51  okubata_ryoma
  copyright�\�L�̏C��

  Revision 1.19  2006/01/12 13:02:34  okubata_ryoma
  �U��ON���̂Ƃ��ȊO�͐U�����~�߂鏈�����s��Ȃ��悤�ɏC��

  Revision 1.18  2005/12/08 07:04:45  okubata_ryoma
  ctrdg_ex_data��NULL�������Ƃ��̏������C��

  Revision 1.17  2005/11/22 08:54:16  okubata_ryoma
  �R�����g���C��

  Revision 1.16  2005/11/21 03:55:39  okubata_ryoma
  is_enable�̏����̒ǉ�

  Revision 1.15  2005/11/21 00:40:19  okubata_ryoma
  �R�����g�C��

  Revision 1.14  2005/11/10 08:58:36  okubata_ryoma
  �T�C�Y�̍팸�ƏC��

  Revision 1.13  2005/11/02 07:20:10  okubata_ryoma
  #ifdef SDK_COMPONENT_VIB�̒ǉ�

  Revision 1.12  2005/11/01 02:56:59  okubata_ryoma
  vib���C�u�����ɑΉ�

  Revision 1.11  2005/02/28 05:26:03  yosizaki
  do-indent.

  Revision 1.10  2004/12/20 00:59:49  terui
  Add "WVR_Shutdown" in CTRDGi_TerminateARM7

  Revision 1.9  2004/09/27 13:47:01  yada
  only arrange comments

  Revision 1.8  2004/09/16 04:18:04  yada
  fix a little

  Revision 1.7  2004/09/14 12:20:39  yada
  stop sound

  Revision 1.6  2004/09/14 11:46:40  yada
  fix a little

  Revision 1.5  2004/09/14 09:58:54  yada
  consider for SMALL_BUILD

  Revision 1.4  2004/09/14 08:53:16  yada
  separate callback to 2 function

  Revision 1.3  2004/09/14 07:22:32  yada
  fix a little

  Revision 1.2  2004/09/14 06:09:44  yada
  check cartridge pulled out in ARM7

  Revision 1.1  2004/09/13 10:45:14  yada
  initial release.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include <nitro/ctrdg.h>
#include "../include/ctrdg_sp.h"
#include <nitro/snd/common/global.h>
#include <nitro/wvr.h>

//----------------------------------------------------------------------------

static CTRDGWorkSp ctw_sp;
VibSwitch current_vib = VIB_STOP;

#ifdef SDK_COMPONENT_VIB
static u16 lock_id;
static OSAlarm pulse_edge_alarm;

#define  ALARM_RETRYINTERVAL     (OS_MilliSecondsToTicks(1))    // ���g���C���̑҂�����
#define  SPINWAIT_RETRYINTERVAL  33000 // ���g���C���̑҂�����(ctrdg_ex_data��NULL�̏ꍇ)
#endif /* SDK_COMPONENT_VIB */

//----------------------------------------------------------------------------

static void CTRDGi_CallbackForInitModuleInfo(PXIFifoTag tag, u32 data, BOOL err);
static void CTRDGi_CallbackForPulledOut(PXIFifoTag tag, u32 data, BOOL err);
static BOOL CTRDGi_IsNinLogoOfAgb(u16 *logop);
static void CTRDGi_TerminateARM7(void);
static void CTRDGi_CallbackForSetPhi(PXIFifoTag tag, u32 data, BOOL err);

#ifdef SDK_COMPONENT_VIB
static void CTRDGi_CallbackForCTREx(PXIFifoTag tag, u32 data, BOOL err);
//static void CTRDGi_VibPulseControl(void * ctrdg_ex_data);
static void CTRDGi_VibOnOff(VibSwitch sw);
static inline u32 get_vib_tick(CTRDGPulseVib * ctrdg_ex_data);
static inline u32 get_stop_tick(CTRDGPulseVib * ctrdg_ex_data);
#endif /* SDK_COMPONENT_VIB */

/*---------------------------------------------------------------------------*
  Name:         CTRDG_Init

  Description:  initialize cartridge functions

  Arguments:    None

  Returns:      None
 *---------------------------------------------------------------------------*/
void CTRDG_Init(void)
{
    static BOOL isInitialized;

    /* nioufw: firmware version = older SDK: only the once-guard and CTRDGi_InitCommon()
       (no OS_InitTick/OS_InitAlarm, no lock ID allocation). */
    if (isInitialized)
    {
        return;
    }
    isInitialized = TRUE;

    CTRDGi_InitCommon();
}

/*---------------------------------------------------------------------------*
  Name:         CTRDGi_InitModuleInfo

  Description:  initialize the information of peripheral device around cartridge

                Because try lock cartridge, in case another processor had locked,
                wait till its was released.

  Arguments:    None

  Returns:      None
 *---------------------------------------------------------------------------*/

void CTRDGi_InitModuleInfo(void)
{
#ifndef SDK_SMALL_BUILD

    OSIrqMask lastIE;
    BOOL    lastIME;
    static BOOL isInitialized;

    CTRDGModuleInfo *cip = CTRDGi_GetModuleInfoAddr();

    if (isInitialized)
    {
        return;
    }
    isInitialized = TRUE;

    if (!(reg_OS_PAUSE & REG_OS_PAUSE_CHK_MASK))
    {
        return;
    }

    lastIE = OS_SetIrqMask(OS_IE_MPFIFO_RECV);
    lastIME = OS_EnableIrq();

    while (ctw_sp.status != CTRDG_STATUS_INIT_MODULE_INFO)
    {
        SVC_WaitByLoop(0x100);
    }

    {
        CTRDGHeader *chp =
            (CTRDGHeader *)(HW_MAIN_MEM +
                            ((ctw_sp.
                              cmd32[0] & CTRDG_PXI_COMMAND_PARAM_MASK) >>
                             CTRDG_PXI_COMMAND_PARAM_SHIFT) * 32);

        cip->isAgbCartridge = CTRDGi_IsNinLogoOfAgb((u16 *)(chp->nintendoLogo));
    }

    //---- send message to ARM9
    CTRDGi_SendtoPxi(CTRDG_PXI_COMMAND_INIT_MODULE_INFO);

    (void)OS_RestoreIrq(lastIME);
    (void)OS_SetIrqMask(lastIE);

#endif // SDK_SMALL_BUILD
}

/*---------------------------------------------------------------------------*
  Name:         CTRDGi_CallbackForInitModuleInfo

  Description:  callback to receive data from PXI

  Arguments:    tag  : tag from PXI (unused)
                data : data from PXI
                err  : error bit (unused)

  Returns:      None
 *---------------------------------------------------------------------------*/
static void CTRDGi_CallbackForInitModuleInfo(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused( tag, err )

    if ((data & CTRDG_PXI_COMMAND_MASK) == CTRDG_PXI_COMMAND_INIT_MODULE_INFO)
    {
        ctw_sp.cmd32[0] = data;
        ctw_sp.status = CTRDG_STATUS_INIT_MODULE_INFO;
    }
    else
    {
#ifndef SDK_FINALROM
        OS_Panic("illegal Cartridge pxi command.");
#else
        OS_Panic("");
#endif
    }
}

/*---------------------------------------------------------------------------*
  Name:         CTRDGi_CallbackForPulledOut

  Description:  callback to receive data from PXI

  Arguments:    tag  : tag from PXI (unused)
                data : data from PXI
                err  : error bit (unused)

  Returns:      None
 *---------------------------------------------------------------------------*/
void CTRDGi_CallbackForPulledOut(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused( tag, err )

    if ((data & CTRDG_PXI_COMMAND_MASK) == CTRDG_PXI_COMMAND_TERMINATE)
    {
        CTRDGi_TerminateARM7();
    }
    else
    {
#ifndef SDK_FINALROM
        OS_Panic("illegal Cartridge pxi command.");
#else
        OS_Panic("");
#endif
    }
}

#ifdef SDK_COMPONENT_VIB
/*---------------------------------------------------------------------------*
  Name:         CTRDGi_CallbackForCTREx

  Description:  callback to receive data from PXI

  Arguments:    tag  : tag from PXI (unused)
                data : data from PXI
                err  : error bit (unused)

  Returns:      None
 *---------------------------------------------------------------------------*/
static void CTRDGi_CallbackForCTREx(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused( tag, err )

    // �ŏ��̓L���X�g����data�������ɃA���[���n���h���������I�ɌĂт܂��B
    CTRDG_VibPulseEdgeUpdate((void *)data);
}

/*---------------------------------------------------------------------------*
  Name:         CTRDG_VibPulseEdgeUpdate

  Description:  �ݒ肵���^�C�~���O��ON/OFF��؂�ւ���

  Arguments:    ctrdg_ex_data  : NULL�Ȃ�VIB_STOP
                                 CTRDGPulseVib�\���̂ւ̃|�C���^�Ȃ炻�̃f�[�^�𔽉f����pulse���X�^�[�g���܂��B

  Returns:      None
 *---------------------------------------------------------------------------*/
void CTRDG_VibPulseEdgeUpdate(void *ctrdg_ex_data)
{
    BOOL    is_locked_by_other;

#ifdef MESURE_PROCESSING_TIME
    OSTick  tick = OS_GetTick();
#endif
    // repeat_num �̉񐔂����p���X�Z�b�g���J��Ԃ�
    if (ctrdg_ex_data && (((CTRDGPulseVib *) ctrdg_ex_data)->current_pos == 0))
    {
        ((CTRDGPulseVib *) ctrdg_ex_data)->current_count++;
        if (((CTRDGPulseVib *) ctrdg_ex_data)->repeat_num != 0
            && ((CTRDGPulseVib *) ctrdg_ex_data)->current_count >
            ((CTRDGPulseVib *) ctrdg_ex_data)->repeat_num)
        {
            ctrdg_ex_data = NULL;

#ifdef MESURE_PROCESSING_TIME
            processing_tick += OS_GetTick() - tick;
#endif
            // return;
        }
    }
    
    // �U��OFF��p
    if (!ctrdg_ex_data || !(((CTRDGPulseVib *) ctrdg_ex_data)->is_enable))
    {
        OSIntrMode irq = OS_DisableInterrupts();        // ctrdg_ex_data��NULL�ŐU�����~�߂ɂ��āA����lock_id�ł��ł�ARM7�������b�N���Ă���Ƃ���
        // ����𗘗p���āA�U�����~�߂鏈�����s���̂ŁA
        // ���łɃ��b�N���Ă��������A������̏������Ƀ��b�N���������Ȃ��悤�ɁA���荞�݋֎~�ɂ���B
        if (current_vib == VIB_START)  // �U����ON�̂Ƃ��̂ݐU�����~�߂鏈�����s��
        {
            BOOL    finished_stop_process = 0;  // VIB_STOP�̏������I�������TRUE
            while (!finished_stop_process)
            {
                is_locked_by_other = (OS_ReadOwnerOfLockCartridge() & OS_SUBP_LOCKED_FLAG);     // ���łɑ���lock_id��ARM7�����b�N���Ă���Ƃ���0�ȊO
                if (is_locked_by_other || (OS_TryLockCartridge(lock_id) == OS_LOCK_SUCCESS))
                {
                    CTRDGi_VibOnOff(VIB_STOP);
                    finished_stop_process = TRUE;
                    if (!is_locked_by_other)
                    {
                        (void)OS_UnlockCartridge(lock_id);
                    }
                }
                else
                {
                    // �U��OFF��p�̏ꍇ�̓J�[�h�����Ȃǂ����ɐU�����~�߂�������
                    // Lock�Ɏ��s���Ă�alarm�ő҂̂ł͂Ȃ�SpinWait�ő҂�
                    OS_SpinWait(SPINWAIT_RETRYINTERVAL);
                    continue;
                }
            }
        }
        OS_CancelAlarm(&pulse_edge_alarm);      // �U�����~�߂鏈�������Ă����Ȃ��Ă��A���[���͎~�߂�
        (void)OS_RestoreInterrupts(irq);
    }
    // �p���X����p
    else if (ctrdg_ex_data)
    {
        // �p���X����p�͊��荞�݋֎~��Ԃŏ�������Ȃ���΂Ȃ�Ȃ��B
        is_locked_by_other = (OS_ReadOwnerOfLockCartridge() & OS_SUBP_LOCKED_FLAG);
        if (is_locked_by_other || (OS_TryLockCartridge(lock_id) == OS_LOCK_SUCCESS))
        {
            if (((CTRDGPulseVib *) ctrdg_ex_data)->current_pos ==
                ((CTRDGPulseVib *) ctrdg_ex_data)->rest_pos)
            {
                // enter between pulse sets.
                CTRDGi_VibOnOff(VIB_STOP);
                OS_SetAlarm(&pulse_edge_alarm, ((CTRDGPulseVib *) ctrdg_ex_data)->rest_tick,
                            CTRDG_VibPulseEdgeUpdate, ((CTRDGPulseVib *) ctrdg_ex_data));
                ((CTRDGPulseVib *) ctrdg_ex_data)->current_pos = 0;
            }
            else if (((CTRDGPulseVib *) ctrdg_ex_data)->current_pos & 1)
            {                          // vb_start �̂Ƃ� pulse_vib.c ���瑗���Ă��� current_pos���P�Ȃ̂ň�񂾂����ʂ�stop���鏈���������Ă��܂�
                // �Ȃ̂ŁAcurrent_pos�ɂO�����āA����p���X�Z�b�g���J��Ԃ��Ƃ���̔��菈����ύX����΂������B�i�������������灄�Ɂj
                // enter off time.                      // �������A���[������������A�p���X�Z�b�g�̈�ԍŌ��ON�̐ݒ肪�����ɂȂ�
                CTRDGi_VibOnOff(VIB_STOP);
                OS_SetAlarm(&pulse_edge_alarm, get_stop_tick((CTRDGPulseVib *) ctrdg_ex_data),
                            CTRDG_VibPulseEdgeUpdate, ((CTRDGPulseVib *) ctrdg_ex_data));
                ((CTRDGPulseVib *) ctrdg_ex_data)->current_pos++;
            }
            else
            {
                // enter on time.
                CTRDGi_VibOnOff(VIB_START);
                OS_SetAlarm(&pulse_edge_alarm, get_vib_tick((CTRDGPulseVib *) ctrdg_ex_data),
                            CTRDG_VibPulseEdgeUpdate, ((CTRDGPulseVib *) ctrdg_ex_data));
                ((CTRDGPulseVib *) ctrdg_ex_data)->current_pos++;
            }
            
            if (!is_locked_by_other)
            {
                (void)OS_UnlockCartridge(lock_id);
            }
        }
        else
        {
            OS_SetAlarm(&pulse_edge_alarm, ALARM_RETRYINTERVAL, CTRDG_VibPulseEdgeUpdate,
                        ((CTRDGPulseVib *) ctrdg_ex_data));
        }
    }

#ifdef MESURE_PROCESSING_TIME
    processing_tick += OS_GetTick() - tick;
#endif
}

/*-----------------------------------------------------------------------*
                    Local Function Definition
 *-----------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         CTRDGi_VibPulseControl

  Description:  �ݒ肵���^�C�~���O��ON/OFF��؂�ւ���

  Arguments:    ctrdg_ex_data  : NULL�Ȃ�VIB_STOP
                                 CTRDGPulseVib�\���̂ւ̃|�C���^�Ȃ炻�̃f�[�^�𔽉f����pulse���X�^�[�g���܂��B

  Returns:      None
 *---------------------------------------------------------------------------*/
/*
static void CTRDGi_VibPulseControl(void * ctrdg_ex_data)
{
    if (!ctrdg_ex_data || !(((CTRDGPulseVib *)ctrdg_ex_data)->is_enable)) {  // ctrdg_ex_data��NULL�A��������is_enable��FALSE�Ȃ�stop
        CTRDGi_VibOnOff(VIB_STOP);
        OS_CancelAlarm(&pulse_edge_alarm);
//            (void)OS_UnlockCartridge(lock_id);
    }
    else if (((CTRDGPulseVib *)ctrdg_ex_data)->current_pos == ((CTRDGPulseVib *)ctrdg_ex_data)->rest_pos) {
        // enter between pulse sets.
        CTRDGi_VibOnOff(VIB_STOP);
//            (void)OS_UnlockCartridge(lock_id);
        OS_SetAlarm(&pulse_edge_alarm, ((CTRDGPulseVib *)ctrdg_ex_data)->rest_tick, CTRDG_VibPulseEdgeUpdate, ((CTRDGPulseVib *)ctrdg_ex_data));
        ((CTRDGPulseVib *)ctrdg_ex_data)->current_pos = 0;
    } else if (((CTRDGPulseVib *)ctrdg_ex_data)->current_pos & 1) { // vb_start �̂Ƃ� pulse_vib.c ���瑗���Ă��� current_pos���P�Ȃ̂ň�񂾂����ʂ�stop���鏈���������Ă��܂�
                                                // �Ȃ̂ŁAcurrent_pos�ɂO�����āA����p���X�Z�b�g���J��Ԃ��Ƃ���̔��菈����ύX����΂������B�i�������������灄�Ɂj
        // enter off time.                      // �������A���[������������A�p���X�Z�b�g�̈�ԍŌ��ON�̐ݒ肪�����ɂȂ�
        CTRDGi_VibOnOff(VIB_STOP);
//            (void)OS_UnlockCartridge(lock_id);
        OS_SetAlarm(&pulse_edge_alarm, get_stop_tick((CTRDGPulseVib *)ctrdg_ex_data), CTRDG_VibPulseEdgeUpdate, ((CTRDGPulseVib *)ctrdg_ex_data));
        ((CTRDGPulseVib *)ctrdg_ex_data)->current_pos++;
    } else {
        // enter on time.
        CTRDGi_VibOnOff(VIB_START);
//            (void)OS_UnlockCartridge(lock_id);
        OS_SetAlarm(&pulse_edge_alarm, get_vib_tick((CTRDGPulseVib *)ctrdg_ex_data), CTRDG_VibPulseEdgeUpdate, ((CTRDGPulseVib *)ctrdg_ex_data));
        ((CTRDGPulseVib *)ctrdg_ex_data)->current_pos++;
    }
}
*/

/*---------------------------------------------------------------------------*
  Name:         CTRDGi_VibOnOff

  Description:  vib ON/OFF

  Arguments:    sw  : vib ON/OFF

  Returns:      None
 *---------------------------------------------------------------------------*/
static void CTRDGi_VibOnOff(VibSwitch sw)
{
    current_vib = sw;
    *(vu16 *)VIB_ADDRESS = (u16)sw;
}

// pulse ON time �̎擾
static inline u32 get_vib_tick(CTRDGPulseVib * ctrdg_ex_data)
{

    return ctrdg_ex_data->vib_tick[ctrdg_ex_data->current_pos >> 1];
}

// pulse OFF time �̎擾
static inline u32 get_stop_tick(CTRDGPulseVib * ctrdg_ex_data)
{

    return ctrdg_ex_data->stop_tick[ctrdg_ex_data->current_pos >> 1];
}
#endif /* SDK_COMPONENT_VIB */

/*---------------------------------------------------------------------------*
  Name:         CTRDGi_IsNinLogoOfAgb

  Description:  is callback to receive data from PXI

  Arguments:    tag  : tag from PXI (unused)
                data : data from PXI
                err  : error bit

  Returns:      None
 *---------------------------------------------------------------------------*/

#define AGB_MASK1_OFFSET            0x9c
#define AGB_MASK2_OFFSET            0x9e
#define AGB_TITLE_NAME_OFFSET       0xa0

static BOOL CTRDGi_IsNinLogoOfAgb(u16 *logop)
{
    CTRDGHeader *chp = (CTRDGHeader *)HW_CTRDG_ROM;
    u16    *logo_orgp = (u16 *)chp->nintendoLogo;
    u16     lockID;
    BOOL    retval = TRUE;
    int     i;

    lockID = (u16)OS_GetLockID();

    (void)OS_LockCartridge(lockID);

    for (i = 0; i < (AGB_TITLE_NAME_OFFSET - 4) / 2; i++)
    {
        u16     cmpMask = 0xffff;
        if (i == (AGB_MASK1_OFFSET - 4) / 2)
        {
            cmpMask ^= 0x84;
        }
        else if (i == (AGB_MASK2_OFFSET - 4) / 2)
        {
            cmpMask ^= 0x03;
        }

        if ((logop[i] & cmpMask) != logo_orgp[i])
        {
            retval = FALSE;
            break;
        }
    }

    (void)OS_UnLockCartridge(lockID);

    OS_ReleaseLockID(lockID);

    return retval;
}

//================================================================================
//       for POLLING
//================================================================================
/*---------------------------------------------------------------------------*
  Name:         CTRDG_CheckPullOut_Polling()

  Description:  polling that cartridge is pulled out

  Arguments:    None

  Returns:      None
 *---------------------------------------------------------------------------*/
#define CTRDG_POLLING_INTERVAL 10
#define CTRDGi_COUNT_NOT_SET 0xffffffff

void CTRDG_CheckPullOut_Polling(void)
{
    static u32 nextCount = CTRDGi_COUNT_NOT_SET;
    static BOOL isCartridgePullOut = FALSE;
    static BOOL isFirstCheck = TRUE;
    static BOOL skipCheck = FALSE;

#ifndef SDK_SMALL_BUILD
    //---- if first calling
    if (nextCount == CTRDGi_COUNT_NOT_SET)
    {
        nextCount = OS_GetVBlankCount() + CTRDG_POLLING_INTERVAL;
        return;
    }

    //---- if skip flag  or  cartridge already pulled out  or  check time not come yet, just return.
    if (skipCheck || isCartridgePullOut || OS_GetVBlankCount() < nextCount)
    {
        return;
    }
    nextCount = OS_GetVBlankCount() + CTRDG_POLLING_INTERVAL;

    //---------------- check cartridge pulled out
    //---- check cartridge
    isCartridgePullOut = CTRDG_IsPulledOut();

    //---- if no cartridge...
    if (!CTRDG_IsExisting())
    {
        if (isFirstCheck)
        {
            skipCheck = TRUE;
            return;
        }
        isCartridgePullOut = TRUE;
    }
    isFirstCheck = FALSE;

    //---------------- if cartridge pulled out, tell that to ARM9
    if (isCartridgePullOut)
    {
        while (PXI_SendWordByFifo(PXI_FIFO_TAG_CTRDG, CTRDG_PXI_COMMAND_PULLED_OUT, FALSE) !=
               PXI_FIFO_SUCCESS)
        {
            OS_Sleep(100 /*msec */ );
        }
    }
#endif
}

//================================================================================
//         TERMINATION
//================================================================================
static void CTRDGi_TerminateARM7(void)
{
    //VIB_STOP
    CTRDG_VibPulseEdgeUpdate(NULL);

    //---- stop sound
    SND_BeginSleep();

    //---- stop wireless hardware
    WVR_Shutdown();

    //---- terminate
    OS_Terminate();
}

//================================================================================
//		for PHI setting
//================================================================================
/*---------------------------------------------------------------------------*
  Name:         CTRDGi_CallbackForSetPhi

  Description:  callback to receive data from PXI for set PHI output clock

  Arguments:    tag  : tag from PXI (unused)
                data : data from PXI
                err  : error bit (unused)

  Returns:      None
 *---------------------------------------------------------------------------*/
static void CTRDGi_CallbackForSetPhi(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused( tag, err )
	if ( (data & CTRDG_PXI_COMMAND_MASK)== CTRDG_PXI_COMMAND_SET_PHI)
	{
		CTRDGPhiClock param =
			(CTRDGPhiClock)((data & CTRDG_PXI_COMMAND_PARAM_MASK) >> CTRDG_PXI_COMMAND_PARAM_SHIFT);

		//---- set PHI output clock
		MIi_SetPhiClock( (MIiPhiClock)param );

		//---- send response
		{
			u32 data = CTRDG_PXI_COMMAND_SET_PHI_RESULT;
			while (PXI_SendWordByFifo(PXI_FIFO_TAG_CTRDG_PHI, data, FALSE) != PXI_FIFO_SUCCESS)
			{
				SVC_WaitByLoop(1);
			}
		}
	}
    else
    {
#ifndef SDK_FINALROM
        OS_Panic("illegal Cartridge pxi command.");
#else
        OS_Panic("");
#endif
    }
}
