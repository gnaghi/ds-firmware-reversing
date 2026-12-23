/* nioufw-cc: 2004/b56 */  /* the firmware sound library was built with mwccarm 2.0 build 56 (2004) */
/* nioufw: NitroSDK 3.2 snd_channel.c adapted to the firmware's older sound library (2026-09-23): the master-pan
   feature (sOrgPan[] / sMasterPan) does not exist in the firmware; its lines are kept under
   #ifdef NIOUFW_SND_MASTER_PAN (never defined). Verbatim otherwise. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - SND - libraries
  File:     snd_channel.c

  Copyright 2004-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: snd_channel.c,v $
  Revision 1.24  2006/01/18 02:12:29  kitase_hirotake
  do-indent

  Revision 1.23  2005/04/12 06:16:12  ida
  SNDをNITRO-SDKへ移設

  Revision 1.22  2005/02/21 02:37:17  ida
  警告対策

  Revision 1.21  2005/01/06 02:52:13  ida
  著作権年次表記を更新

  Revision 1.20  2005/01/05 06:47:34  ida
  SND_GetChannelControl関数追加

  Revision 1.19  2004/10/05 06:20:32  ida
  add SND_SetMasterPan

  Revision 1.18  2004/08/20 01:22:47  ida
  miss surround decay

  Revision 1.17  2004/08/19 06:43:18  ida
  modify CalcSurroundDecay

  Revision 1.16  2004/08/03 02:58:47  ida
  fix SNDi_SetSurroundDecay

  Revision 1.15  2004/08/02 05:29:41  ida
  add surround decay

  Revision 1.14  2004/07/16 06:42:49  ida
  fix Project name

  Revision 1.13  2004/06/23 06:22:45  ida
  hwchannel -> channel
  channel -> exchannel

  Revision 1.4  2004/06/21 01:13:18  ida
  fix wrong assertion

  Revision 1.3  2004/06/08 00:52:46  ida
  add volatile

  Revision 1.2  2004/03/26 11:06:00  ida
  change register writing order

  Revision 1.1  2004/03/26 06:25:52  ida
  create snd_drv

  Revision 1.2  2004/03/25 09:53:17  ida
  Channel -> HwChannel

  Revision 1.1  2004/03/08 05:40:27  ida
  rename files

  Revision 1.11  2004/02/23 07:14:56  ida
  for CW optimization

  Revision 1.10  2004/02/23 04:39:29  ida
  fix hold bit bug

  Revision 1.9  2004/02/13 00:50:22  ida
  SPSND -> SND

  Revision 1.8  2004/02/13 00:18:01  ida
  header moved

  Revision 1.7  2004/02/12 00:27:49  ida
  workaround register

  Revision 1.6  2004/02/10 02:04:07  ida
  Add comments

  Revision 1.5  2004/02/10 01:21:52  ida
  remove SNDChannelVolume

  Revision 1.4  2004/02/10 01:08:25  ida
  u32 -> int

  Revision 1.3  2004/02/05 07:09:02  yasu
  change SDK prefix iris -> nitro

  Revision 1.2  2004/01/30 07:03:13  ida
  Changed volume shift setting

  Revision 1.1  2004/01/13 02:06:58  ida
  Initial version

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include <nitro/snd/common/channel.h>

/******************************************************************************
	macro definition
 ******************************************************************************/

#define SURROUND_CHANNEL_MASK 0xfff5

/******************************************************************************
	static variable
 ******************************************************************************/

int     sSurroundDecay = 0;
int     sMasterPan = -1;
u8      sOrgVolume[SND_CHANNEL_NUM];
u8      sOrgPan[SND_CHANNEL_NUM];

/******************************************************************************
	static function declaration
 ******************************************************************************/

int     CalcSurroundDecay(int volume, int pan);

/******************************************************************************
	public function
 ******************************************************************************/

/*---------------------------------------------------------------------------*
  Name:         SND_SetupChannelPcm

  Description:  Setup channel for playing PCM

  Arguments:    

  Returns:      None
 *---------------------------------------------------------------------------*/
void SND_SetupChannelPcm(int chNo,
                         const void *dataaddr,
                         SNDWaveFormat format,
                         SNDChannelLoop loop,
                         int loopStart,
                         int loopLen, int volume, SNDChannelDataShift shift, int timer, int pan)
{
    const int offset = SND_CHANNEL_REG_OFFSET(chNo);

    SDK_MINMAX_ASSERT(chNo, SND_CHANNEL_MIN, SND_CHANNEL_MAX);
    SDK_MINMAX_ASSERT(loopLen, 0, SND_CHANNEL_LOOP_LEN_MAX);
    SDK_ASSERT(((u32)dataaddr & ~SND_CHANNEL_SAD_MASK) == 0);
    SDK_MINMAX_ASSERT(loopStart, 0, SND_CHANNEL_LOOP_START_MAX);
    SDK_MINMAX_ASSERT(loopLen, 0, SND_CHANNEL_LOOP_LEN_MAX);
    SDK_MINMAX_ASSERT(volume, SND_CHANNEL_VOLUME_MIN, SND_CHANNEL_VOLUME_MAX);
    SDK_MINMAX_ASSERT(timer, SND_CHANNEL_TIMER_MIN, SND_CHANNEL_TIMER_MAX);
    SDK_MINMAX_ASSERT(pan, SND_CHANNEL_PAN_MIN, SND_CHANNEL_PAN_MAX);


    sOrgVolume[chNo] = (u8)volume;
    if (sSurroundDecay > 0 && ((1 << chNo) & SURROUND_CHANNEL_MASK))
    {
        volume = CalcSurroundDecay(volume, pan);
    }

#ifdef SDK_TEG
    pan = 127 - pan;
#endif

    *((REGType32v *)(REG_SOUND0CNT_ADDR + offset)) = REG_SND_SOUND0CNT_FIELD(FALSE, format, loop, 0,    /* duty */
                                                                             pan, 0,    /* hold */
                                                                             shift, volume);

    *((REGType16v *)(REG_SOUND0TMR_ADDR + offset)) = (u16)(0x10000 - timer);
    *((REGType16v *)(REG_SOUND0RPT_PT_ADDR + offset)) = (u16)loopStart;
    *((REGType32v *)(REG_SOUND0RPT_LEN_ADDR + offset)) = (u32)loopLen;
    *((REGType32v *)(REG_SOUND0SAD_ADDR + offset)) = (u32)dataaddr;
}

/*---------------------------------------------------------------------------*
  Name:         SND_SetupChannelPsg

  Description:  Setup channel for playing PSG

  Arguments:    

  Returns:      None
 *---------------------------------------------------------------------------*/
void SND_SetupChannelPsg(int chNo,
                         SNDDuty duty, int volume, SNDChannelDataShift shift, int timer, int pan)
{
    const int offset = SND_CHANNEL_REG_OFFSET(chNo);

    SDK_MINMAX_ASSERT(chNo, SND_PSG_CHANNEL_MIN, SND_PSG_CHANNEL_MAX);
    SDK_MINMAX_ASSERT(volume, SND_CHANNEL_VOLUME_MIN, SND_CHANNEL_VOLUME_MAX);
    SDK_MINMAX_ASSERT(timer, SND_CHANNEL_TIMER_MIN, SND_CHANNEL_TIMER_MAX);
    SDK_MINMAX_ASSERT(pan, SND_CHANNEL_PAN_MIN, SND_CHANNEL_PAN_MAX);


    sOrgVolume[chNo] = (u8)volume;
    if (sSurroundDecay > 0 && ((1 << chNo) & SURROUND_CHANNEL_MASK))
    {
        volume = CalcSurroundDecay(volume, pan);
    }

#ifdef SDK_TEG
    pan = 127 - pan;
#endif

    *((REGType32v *)(REG_SOUND0CNT_ADDR + offset)) = REG_SND_SOUND0CNT_FIELD(FALSE, SND_WAVE_FORMAT_PSG, 0,     /* loop */
                                                                             duty, pan, 0,      /* hold */
                                                                             shift, volume);

    *((REGType16v *)(REG_SOUND0TMR_ADDR + offset)) = (u16)(0x10000 - timer);
}

/*---------------------------------------------------------------------------*
  Name:         SND_SetupChannelNoise

  Description:  Setup channel for playing Noise

  Arguments:    

  Returns:      None
 *---------------------------------------------------------------------------*/
void SND_SetupChannelNoise(int chNo, int volume, SNDChannelDataShift shift, int timer, int pan)
{
    const int offset = SND_CHANNEL_REG_OFFSET(chNo);

    SDK_MINMAX_ASSERT(chNo, SND_NOISE_CHANNEL_MIN, SND_NOISE_CHANNEL_MAX);
    SDK_MINMAX_ASSERT(volume, SND_CHANNEL_VOLUME_MIN, SND_CHANNEL_VOLUME_MAX);
    SDK_MINMAX_ASSERT(timer, SND_CHANNEL_TIMER_MIN, SND_CHANNEL_TIMER_MAX);
    SDK_MINMAX_ASSERT(pan, SND_CHANNEL_PAN_MIN, SND_CHANNEL_PAN_MAX);


    sOrgVolume[chNo] = (u8)volume;
    if (sSurroundDecay > 0 && ((1 << chNo) & SURROUND_CHANNEL_MASK))
    {
        volume = CalcSurroundDecay(volume, pan);
    }

#ifdef SDK_TEG
    pan = 127 - pan;
#endif

    *((REGType32v *)(REG_SOUND0CNT_ADDR + offset)) = REG_SND_SOUND0CNT_FIELD(FALSE, SND_WAVE_FORMAT_NOISE, 0,   /* loop */
                                                                             0, /* duty */
                                                                             pan, 0,    /* hold */
                                                                             shift, volume);

    *((REGType16v *)(REG_SOUND0TMR_ADDR + offset)) = (u16)(0x10000 - timer);
}

/*---------------------------------------------------------------------------*
  Name:         SND_StopChannel

  Description:  Stop channel

  Arguments:    chNo - channel number
                flags - flag

  Returns:      none
 *---------------------------------------------------------------------------*/
void SND_StopChannel(int chNo, s32 flags)
{
    REGType32v *reg;
    u32     ctrl;

    SDK_MINMAX_ASSERT(chNo, SND_CHANNEL_MIN, SND_CHANNEL_MAX);

    reg = (REGType32v *)(REG_SOUND0CNT_ADDR + SND_CHANNEL_REG_OFFSET(chNo));
    ctrl = *reg;
    ctrl &= ~REG_SND_SOUND0CNT_E_MASK;
    if (flags & SND_CHANNEL_STOP_HOLD)
        ctrl |= REG_SND_SOUND0CNT_HOLD_MASK;
    *reg = ctrl;
}

/*---------------------------------------------------------------------------*
  Name:         SND_SetChannelVolume

  Description:  Set channel volume

  Arguments:    chNo    channel number
                volume  volume value
                shift   data shift

  Returns:      None
 *---------------------------------------------------------------------------*/
#ifdef SDK_CW_WA_OPT4
#pragma optimization_level 0
#endif
void SND_SetChannelVolume(int chNo, int volume, SNDChannelDataShift shift)
{
    int     pan;

    SDK_MINMAX_ASSERT(chNo, SND_CHANNEL_MIN, SND_CHANNEL_MAX);
    SDK_MINMAX_ASSERT(volume, SND_CHANNEL_VOLUME_MIN, SND_CHANNEL_VOLUME_MAX);

    sOrgVolume[chNo] = (u8)volume;
    if (sSurroundDecay > 0 && ((1 << chNo) & SURROUND_CHANNEL_MASK))
    {
        pan = *((REGType8v *)(REG_SOUND0CNT_PAN_ADDR + SND_CHANNEL_REG_OFFSET(chNo)));
        volume = CalcSurroundDecay(volume, pan);
    }

    *((REGType16v *)(REG_SOUND0CNT_VOL_16_ADDR + SND_CHANNEL_REG_OFFSET(chNo))) = REG_SND_SOUND0CNT_VOL_16_FIELD(0,     /* hold */
                                                                                                                 shift,
                                                                                                                 volume);
}

#ifdef SDK_CW_WA_OPT4
#pragma optimization_level 4
#endif

/*---------------------------------------------------------------------------*
  Name:         SND_SetChannelTimer

  Description:  Set channel timer

  Arguments:    chNo      channel number
                timer     channel timer value

  Returns:      none
 *---------------------------------------------------------------------------*/
void SND_SetChannelTimer(int chNo, int timer)
{
    SDK_MINMAX_ASSERT(chNo, SND_CHANNEL_MIN, SND_CHANNEL_MAX);
    SDK_MINMAX_ASSERT(timer, SND_CHANNEL_TIMER_MIN, SND_CHANNEL_TIMER_MAX);

    *((REGType16v *)(REG_SOUND0TMR_ADDR + SND_CHANNEL_REG_OFFSET(chNo))) = (u16)(0x10000 - timer);
}

/*---------------------------------------------------------------------------*
  Name:         SND_SetChannelPan

  Description:  Set channel panpot

  Arguments:    chNo      channel number
                pan       channel panpot

  Returns:      none
 *---------------------------------------------------------------------------*/
void SND_SetChannelPan(int chNo, int pan)
{
    int     volume;

    SDK_MINMAX_ASSERT(chNo, SND_CHANNEL_MIN, SND_CHANNEL_MAX);
    SDK_MINMAX_ASSERT(pan, SND_CHANNEL_PAN_MIN, SND_CHANNEL_PAN_MAX);


#ifdef SDK_TEG
    pan = 127 - pan;
#endif

    *((REGType8v *)(REG_SOUND0CNT_PAN_ADDR + SND_CHANNEL_REG_OFFSET(chNo))) = (u8)pan;

    if (sSurroundDecay > 0 && ((1 << chNo) & SURROUND_CHANNEL_MASK))
    {
        volume = CalcSurroundDecay(sOrgVolume[chNo], pan);
        *((REGType8v *)(REG_SOUND0CNT_VOL_ADDR + SND_CHANNEL_REG_OFFSET(chNo))) = (u8)volume;
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_IsChannelActive

  Description:  Returns activity of channel

  Arguments:    chNo      channel number

  Returns:      0         if active
                otherwise if non-active
 *---------------------------------------------------------------------------*/
BOOL SND_IsChannelActive(int chNo)
{
    u8      reg;

    SDK_MINMAX_ASSERT(chNo, SND_CHANNEL_MIN, SND_CHANNEL_MAX);

    reg = *((REGType8v *)(REG_SOUND0CNT_8_ADDR + SND_CHANNEL_REG_OFFSET(chNo)));

    return (reg & REG_SND_SOUND0CNT_8_E_MASK) ? TRUE : FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         SND_SetMasterPan

  Description:  Set master pan
                or reset master pan setting

  Arguments:    pan - master pan or -1(reset)

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_SetMasterPan(int pan)
{
    int     chNo;
    int     offset;

    sMasterPan = pan;

    if (pan >= 0)
    {
        for (chNo = 0; chNo < SND_CHANNEL_NUM; chNo++)
        {
            offset = SND_CHANNEL_REG_OFFSET(chNo);
            *((REGType8v *)(REG_SOUND0CNT_PAN_ADDR + offset)) = (u8)pan;
        }
    }
    else
    {
        for (chNo = 0; chNo < SND_CHANNEL_NUM; chNo++)
        {
            offset = SND_CHANNEL_REG_OFFSET(chNo);
            *((REGType8v *)(REG_SOUND0CNT_PAN_ADDR + offset)) = sOrgPan[chNo];
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_GetChannelControl

  Description:  Get channel control register

  Arguments:    chNo - channel number

  Returns:      channel control register
 *---------------------------------------------------------------------------*/
u32 SND_GetChannelControl(int chNo)
{
    SDK_MINMAX_ASSERT(chNo, SND_CHANNEL_MIN, SND_CHANNEL_MAX);

    return *((REGType32v *)(REG_SOUND0CNT_ADDR + SND_CHANNEL_REG_OFFSET(chNo)));
}

/******************************************************************************
	private function
 ******************************************************************************/

/*---------------------------------------------------------------------------*
  Name:         SNDi_SetSurroundDecay

  Description:  Set surround decay

  Arguments:    decay - surround decay

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SNDi_SetSurroundDecay(int decay)
{
    int     chNo;
    int     volume;
    int     pan;
    int     offset;

    sSurroundDecay = decay;

    for (chNo = 0; chNo < SND_CHANNEL_NUM; chNo++)
    {
        if ((1 << chNo) & SURROUND_CHANNEL_MASK)
        {
            offset = SND_CHANNEL_REG_OFFSET(chNo);
            pan = *((REGType8v *)(REG_SOUND0CNT_PAN_ADDR + offset));

            volume = CalcSurroundDecay(sOrgVolume[chNo], pan);

            *((REGType8v *)(REG_SOUND0CNT_VOL_ADDR + offset)) = (u8)volume;
        }
    }
}

/******************************************************************************
	static function
 ******************************************************************************/

/*---------------------------------------------------------------------------*
  Name:         CalcSurroundDecay

  Description:  calculate surround decay

  Arguments:    volume - original volume
                pan    - panning

  Returns:      decayed volume
 *---------------------------------------------------------------------------*/
int CalcSurroundDecay(int volume, int pan)
{
    if (pan < 24)
    {
        volume *= sSurroundDecay * (pan + 40) + ((32767 - sSurroundDecay) << 6);
        volume >>= 15 + 6;
    }
    else if (pan > 104)
    {
        volume *= -sSurroundDecay * (pan - 40) + ((32767 + sSurroundDecay) << 6);
        volume >>= 15 + 6;
    }

    return volume;
}

/*====== End of snd_channel.c ======*/
