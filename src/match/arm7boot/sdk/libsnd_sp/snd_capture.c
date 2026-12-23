/* nioufw-cc: 2004/b56 */  /* the firmware sound library was built with mwccarm 2.0 build 56 (2004) */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - SND - libraries
  File:     snd_capture.c

  Copyright 2004-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: snd_capture.c,v $
  Revision 1.19  2006/01/18 02:12:29  kitase_hirotake
  do-indent

  Revision 1.18  2005/04/13 00:13:29  ida
  著作権年次表記を更新

  Revision 1.17  2005/04/12 06:16:12  ida
  SNDをNITRO-SDKへ移設

  Revision 1.8  2004/07/16 06:42:49  ida
  fix Project name

  Revision 1.7  2004/07/06 07:45:30  ida
  change function argument

  Revision 1.6  2004/07/05 06:27:41  ida
  SNDCaptureId -> SNDCapture

  Revision 1.5  2004/06/23 06:21:58  ida
  hwcapture -> capture

  Revision 1.4  2004/06/21 01:12:01  ida
  change capture interface

  Revision 1.3  2004/05/11 08:07:33  ida
  fix wrong comment

  Revision 1.2  2004/05/06 01:40:47  ida
  use doPeriodicProc flag

  Revision 1.1  2004/03/26 06:25:52  ida
  create snd_drv

  Revision 1.15  2004/03/25 09:52:02  ida
  SNDCap -> SNDCapture

  Revision 1.14  2004/03/24 06:22:53  ida
  SNDi_Snd -> SNDi_

  Revision 1.13  2004/03/22 02:15:27  ida
  add comment

  Revision 1.12  2004/03/10 06:31:53  ida
  SND_Snd -> SND_

  Revision 1.11  2004/03/08 05:49:26  ida
  rename capture.c -> snd_capture.c

  Revision 1.2  2004/02/19 07:19:44  ida
  NNS_ -> SND_

  Revision 1.1  2004/02/19 07:07:52  ida
  add NITRO System snd libraries

  Revision 1.2  2004/02/16 06:22:07  ida
  (none)

  Revision 1.1  2004/02/13 01:42:05  ida
  initial version

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include <nitro/snd/common/capture.h>

#include <nitro/misc.h>

/*---------------------------------------------------------------------------*
  Name:         SND_SetupCapture

  Description:  Setup capture

  Arguments:    capture     : target capture
                format : capture format
                buffer_addr : buffer address
                length : buffer length [ word ]
                repeat : repeat flag
                in     : capture input setting
                out    : capture output setting

  Returns:      None
 *---------------------------------------------------------------------------*/
void SND_SetupCapture(SNDCapture capture,
                      SNDCaptureFormat format,
                      void *buffer_addr,
                      int length, BOOL repeat, SNDCaptureIn in, SNDCaptureOut out)
{
    const int offset = SND_CAPTURE_REG_OFFSET * capture;

    SDK_ASSERT(((u32)buffer_addr & ~SND_CAPTURE_DAD_MASK) == 0);
    SDK_MINMAX_ASSERT(length, 0, SND_CAPTURE_LEN_MAX);

    (*(REGType8v *)(REG_SNDCAP0CNT_ADDR + capture)) =
        REG_SND_SNDCAP0CNT_FIELD(0, format, repeat ? SND_CAPTURE_REPEAT_YES : SND_CAPTURE_REPEAT_NO,
                                 in, out);

    (*(REGType32v *)(REG_SNDCAP0DAD_ADDR + offset)) = (u32)buffer_addr;
    (*(REGType16v *)(REG_SNDCAP0LEN_ADDR + offset)) = (u16)length;
}

/*---------------------------------------------------------------------------*
  Name:         SND_IsCaptureActive

  Description:  Check capture active

  Arguments:    capture     : target capture

  Returns:      0         if active
                otherwise if non-active
 *---------------------------------------------------------------------------*/
BOOL SND_IsCaptureActive(SNDCapture capture)
{
    return ((*(REGType8v *)(REG_SNDCAP0CNT_ADDR + capture)) & REG_SND_SNDCAP0CNT_E_MASK) != 0;
}

/*====== End of snd_capture.c ======*/
