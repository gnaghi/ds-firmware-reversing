/* nioufw: private copy of the NitroSDK 3.0 command.h for the ARM9 parts with the firmware's SNDCommandID
   numbering (NitroSDK 2.0 RC1/RC2): ids read from the snd_interface.c wrappers of arm9boot on 2026-09-23
   (STOP_SEQ 1, PLAYER_PARAM 3, TRACK_PARAM 4, START_TIMER 9, STOP_TIMER 10, SETUP_CHANNEL_PCM 11, SETUP_ALARM 15,
   MASTER_VOLUME 19, LOCK_CHANNEL 23), the others follow the 2.0 RC3 order with SURROUND_DECAY moved after
   OUTPUT_SELECTOR; 3.x-only commands get ids >= 100. Rest of the header verbatim. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - SND - include
  File:     command.h

  Copyright 2004-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: command.h,v $
  Revision 1.9  01/18/2006 02:11:19  kitase_hirotake
  do-indent

  Revision 1.8  04/14/2005 06:52:03  ida
  Added SND_COMMAND_PREPARE_SEQ command

  Revision 1.7  03/24/2005 04:35:33  ida
  sound patch for NITRO-System 2005/03/28

  Revision 1.15  03/17/2005 02:11:01  ida
  Added SND_COMMAND_SKIP_SEQ command

  Revision 1.14  03/01/2005 02:14:22  ida
  Added SND_COMMAND_IMMEDIATE flag

  Revision 1.13  02/16/2005 07:47:40  ida
  Added functions to obtain driver information

  Revision 1.12  01/06/2005 04:07:49  ida
  Updated copyright year notation

  Revision 1.11  01/05/2005 07:09:29  ida
  Added SND_COMMAND_COPY_REGISTER

  Revision 1.10  10/05/2004 06:21:16  ida
  add SND_SetMasterPan

  Revision 1.9  08/10/2004 02:29:41  ida
  add SND_StopUnlockedChannel

  Revision 1.8  08/02/2004 05:36:52  ida
  add surround decay

  Revision 1.7  07/13/2004 05:45:28  ida
  change function interface

  Revision 1.6  07/09/2004 06:49:01  ida
  remove SND_COMMAND_CHANNEL_HOLD

  Revision 1.5  07/05/2004 06:33:19  ida
  change symbol name

  Revision 1.4  06/29/2004 06:44:57  ida
  remove SND_GetCurrentCommandList

  Revision 1.3  06/28/2004 07:15:30  ida
  change function interface

  Revision 1.2  06/21/2004 01:18:56  ida
  change function interface

  Revision 1.1  06/11/2004 01:54:24  ida
  port.h -> command.h

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NITRO_SND_COMMON_COMMAND_H_
#define NITRO_SND_COMMON_COMMAND_H_

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
	macro definition
 ******************************************************************************/

#define SND_COMMAND_NOBLOCK     0
#define SND_COMMAND_BLOCK     ( 1 << 0 )
#define SND_COMMAND_IMMEDIATE ( 1 << 1 )

/******************************************************************************
	enum definition
 ******************************************************************************/

typedef enum SNDCommandID
{
    /* nioufw: numbering of the firmware sound library (NITRO SDK 2.0 RC3 order without
       SND_COMMAND_MASTER_PAN), identical to the ARM7 command processor of the ARM7 boot
       (src/match/arm7boot/sdk/include_snd/nitro/snd/common/command.h). The 3.x-only commands get
       out-of-range values so that their (unused) wrappers still compile. */
    SND_COMMAND_START_SEQ = 0,
    SND_COMMAND_STOP_SEQ = 1,
    SND_COMMAND_PAUSE_SEQ = 2,
    SND_COMMAND_PLAYER_PARAM = 3,
    SND_COMMAND_TRACK_PARAM = 4,
    SND_COMMAND_MUTE_TRACK = 5,
    SND_COMMAND_ALLOCATABLE_CHANNEL = 6,
    SND_COMMAND_PLAYER_LOCAL_VAR = 7,
    SND_COMMAND_PLAYER_GLOBAL_VAR = 8,
    SND_COMMAND_START_TIMER = 9,
    SND_COMMAND_STOP_TIMER = 10,
    SND_COMMAND_SETUP_CHANNEL_PCM = 11,
    SND_COMMAND_SETUP_CHANNEL_PSG = 12,
    SND_COMMAND_SETUP_CHANNEL_NOISE = 13,
    SND_COMMAND_SETUP_CAPTURE = 14,
    SND_COMMAND_SETUP_ALARM = 15,
    SND_COMMAND_CHANNEL_TIMER = 16,
    SND_COMMAND_CHANNEL_VOLUME = 17,
    SND_COMMAND_CHANNEL_PAN = 18,
    SND_COMMAND_SURROUND_DECAY = 19,
    SND_COMMAND_MASTER_VOLUME = 20,
    SND_COMMAND_OUTPUT_SELECTOR = 21,
    SND_COMMAND_LOCK_CHANNEL = 22,
    SND_COMMAND_UNLOCK_CHANNEL = 23,
    SND_COMMAND_STOP_UNLOCKED_CHANNEL = 24,
    SND_COMMAND_SHARED_WORK = 25,
    SND_COMMAND_COPY_WORK = 26,
    SND_COMMAND_INVALIDATE_SEQ = 27,
    SND_COMMAND_INVALIDATE_BANK = 28,
    SND_COMMAND_INVALIDATE_WAVE = 29,

    SND_COMMAND_PREPARE_SEQ = 100,     /* not in the firmware (NitroSDK 3.x) */
    SND_COMMAND_START_PREPARED_SEQ = 101,
    SND_COMMAND_SKIP_SEQ = 102,
    SND_COMMAND_READ_DRIVER_INFO = 103,
    SND_COMMAND_MASTER_PAN = 104
}
SNDCommandID;

/******************************************************************************
	structure definition
 ******************************************************************************/

typedef struct SNDCommand
{
    struct SNDCommand *next;
    SNDCommandID id;
    u32     arg[4];
}
SNDCommand;

/******************************************************************************
	public function declaration
 ******************************************************************************/

void    SND_CommandInit(void);

#ifdef SDK_ARM9

struct SNDCommand *SND_AllocCommand(u32 flags);
void    SND_PushCommand(struct SNDCommand *command);

const SNDCommand *SND_RecvCommandReply(u32 flags);

BOOL    SND_FlushCommand(u32 flags);

void    SND_WaitForCommandProc(u32 tag);
void    SND_WaitForFreeCommand(int count);

u32     SND_GetCurrentCommandTag(void);
BOOL    SND_IsFinishedCommandTag(u32 tag);


int     SND_CountFreeCommand(void);
int     SND_CountReservedCommand(void);
int     SND_CountWaitingCommand(void);

#else  /* SDK_ARM7*/

void    SND_CommandProc(void);

#endif /* SDK_ARM9*/

#ifdef __cplusplus
} /* extern "C"*/
#endif

#endif /* NITRO_SND_COMMON_COMMAND_H_ */
