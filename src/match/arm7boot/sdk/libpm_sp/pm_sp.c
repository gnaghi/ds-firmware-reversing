/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi - pm
  File:     pm_sp.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_sp.c,v $
  Revision 1.15  2006/01/18 02:12:27  kitase_hirotake
  do-indent

  Revision 1.14  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.13  2004/10/04 11:20:47  yada
  treat backlight status in sleeping, and recover

  Revision 1.12  2004/09/15 09:53:56  yada
  only change comment

  Revision 1.11  2004/09/06 13:08:42  terui
  SPI処理予約方式の実装に伴う修正。

  Revision 1.10  2004/08/26 08:11:18  yada
  change process for accessing pmic register

  Revision 1.9  2004/08/24 05:18:01  yada
  PM_SetSelfBlink -> PM_SetLEDPattern

  Revision 1.8  2004/08/23 08:08:52  yada
  add LED self blink

  Revision 1.7  2004/08/05 06:04:06  yada
  PMi_Sleep -> PMi_DoSleep

  Revision 1.6  2004/08/03 08:38:57  yada
  consider for turning LCD off

  Revision 1.5  2004/08/02 02:18:08  yada
  pm_stop.h -> pm_sleep.h

  Revision 1.4  2004/08/02 00:39:09  yada
  fix getting privilege line

  Revision 1.3  2004/07/31 01:33:54  yada
  add getting privilege to access SPI device and wakeup SPI thread

  Revision 1.2  2004/07/29 08:59:45  yada
  (none)

  Revision 1.1  2004/05/25 01:06:24  terui
  PMライブラリをSPIライブラリから分離

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include <nitro/pxi.h>
#include <nitro/exi.h>
#include <nitro/spi.h>
#include <nitro/spi/common/type.h>
#include <nitro/spi/common/pm_common.h>
#include "../include/spi_sp.h"
#include "../include/pm_sp.h"
#include "../include/pm_send.h"
#include "../include/pm_pmic.h"
#include "../include/pm_utility.h"
#include "../include/pm_sleep.h"
#include "../include/pm_selfBlink.h"

BOOL    PMi_Initialized = FALSE;

BOOL    PMi_Status = FALSE;
u16     PMi_TriggerBL = 0;             // trigger | backlight
u16     PMi_KeyPattern = 0;

PMWork  PMi_Work;

//================================================================================

#define PMi_GetPxiCommand(x)        ( ((x) & 0xff00 ) >> 8 )
#define PMi_GetPxiIndex(x)          ( ((x) & SPI_PXI_INDEX_MASK ) >> SPI_PXI_INDEX_SHIFT )
#define PMi_GetPxiData(x)           ( ((x) & SPI_PXI_DATA_MASK  ) >> SPI_PXI_DATA_SHIFT )       // 16bit
#define PMi_GetPxiDataLo(x)         ( ((x) & 0xff               ) >> SPI_PXI_DATA_SHIFT )       // 8bit

//================================================================================
/*---------------------------------------------------------------------------*
  Name:         PM_Init

  Description:  initialize PM

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void PM_Init(void)
{
    s32     i;

    PMi_Initialized = TRUE;

    //---- clear status
    PMi_Work.status = PM_STATUS_READY;

    //---- clear array for PXI command stack
    for (i = 0; i < SPI_PXI_CONTINUOUS_PACKET_MAX; i++)
    {
        PMi_Work.command[i] = 0x0000;
    }
}

/*---------------------------------------------------------------------------*
  Name:         PM_AnalyzeCommand

  Description:  analyze PXI command, and prepare process

  Arguments:    data : query from ARM9 via PXI

  Returns:      None.
 *---------------------------------------------------------------------------*/
void PM_AnalyzeCommand(u32 data)
{
    u16     command;

    //---- if continuous packet, clear PXI command stack array
    if (data & SPI_PXI_START_BIT)
    {
        s32     i;

        for (i = 0; i < SPI_PXI_CONTINUOUS_PACKET_MAX; i++)
        {
            PMi_Work.command[i] = 0x0000;
        }
    }

    //---- store received command
    PMi_Work.command[PMi_GetPxiIndex(data)] = (u16)PMi_GetPxiData(data);

    //---- finish receiving command
    if (data & SPI_PXI_END_BIT)
    {
        //---- get command
        command = (u16)PMi_GetPxiCommand(PMi_Work.command[0]);

        //---- analyze command
        switch (command)
        {
            //---- prepare for sleep start
        case SPI_PXI_COMMAND_PM_SYNC:
            SPIi_ReturnResult(SPI_PXI_COMMAND_PM_SYNC, PM_RESULT_SUCCESS);
            break;

            //---- sleep start
        case SPI_PXI_COMMAND_PM_SLEEP_START:
            //---- reserve to sleep
            if (!SPIi_SetEntry(SPI_DEVICE_TYPE_PM, (u32)command, 2, (u32)(PMi_GetPxiDataLo(PMi_Work.command[0])),       // Trigger
                               (u32)(PMi_GetPxiData(PMi_Work.command[1]))       // KeyPattern
                ))
            {
                //---- failure
                SPIi_ReturnResult(command, SPI_PXI_RESULT_EXCLUSIVE);
            }
            break;

            //---- write register
        case SPI_PXI_COMMAND_PM_REG_WRITE:
            //---- reserve to write register
            if (!SPIi_SetEntry(SPI_DEVICE_TYPE_PM, (u32)command, 2, (u32)(PMi_GetPxiDataLo(PMi_Work.command[0])),       // regNumber
                               (u32)(PMi_GetPxiData(PMi_Work.command[1]))       // param
                ))
            {
                //---- failure
                SPIi_ReturnResult(command, SPI_PXI_RESULT_EXCLUSIVE);
            }
            break;

            //---- read register
        case SPI_PXI_COMMAND_PM_REG_READ:
            //---- reserve to read register
            if (!SPIi_SetEntry(SPI_DEVICE_TYPE_PM, (u32)command, 1, (u32)(PMi_GetPxiData(PMi_Work.command[0]))  // regNumber
                ))
            {                          //---- failure
                SPIi_ReturnResult(command, SPI_PXI_RESULT_EXCLUSIVE);
            }
            break;

            //---- utility command
        case SPI_PXI_COMMAND_PM_UTILITY:
            //---- reserve to do utility command
            if (!SPIi_SetEntry(SPI_DEVICE_TYPE_PM, (u32)command, 1,
                               (u32)(PMi_GetPxiDataLo(PMi_Work.command[0]) << 16) |
                               PMi_GetPxiData(PMi_Work.command[1])))
            {                          //---- failuer
                SPIi_ReturnResult(command, SPI_PXI_RESULT_EXCLUSIVE);
            }
            break;

            //---- LED self blink command
        case SPI_PXI_COMMAND_PM_SELF_BLINK:
            {
                PMLEDPattern pattern = (PMLEDPattern)PMi_GetPxiDataLo(PMi_Work.command[0]);
                PM_SetLEDPattern(pattern);
                SPIi_ReturnResult(SPI_PXI_COMMAND_PM_SELF_BLINK, PM_RESULT_SUCCESS);
            }
            break;

            //---- get LED self blink status
        case SPI_PXI_COMMAND_PM_GET_BLINK:
            SPIi_ReturnResult(SPI_PXI_COMMAND_PM_GET_BLINK, (u16)PM_GetLEDPattern());
            break;

            //---- strange command
        default:
            SPIi_ReturnResult(command, SPI_PXI_RESULT_INVALID_COMMAND);
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         PM_ExecuteProcess

  Description:  exec proc about PMIC
                this function is called from thread that manages SPI

  Arguments:    entry   -   pointer to SPIEntry struct

  Returns:      None.
 *---------------------------------------------------------------------------*/
void PM_ExecuteProcess(SPIEntry * entry)
{
    //---- exclusive control spi
    {
        OSIntrMode e;

        e = OS_DisableInterrupts();
        if (!SPIi_CheckException(SPI_DEVICE_TYPE_PM))
        {
            (void)OS_RestoreInterrupts(e);
            SPIi_ReturnResult((u16)(entry->process), SPI_PXI_RESULT_EXCLUSIVE);
            return;
        }
        SPIi_GetException(SPI_DEVICE_TYPE_PM);
        (void)OS_RestoreInterrupts(e);
    }

    switch (entry->process)
    {
        //---- start sleep
    case SPI_PXI_COMMAND_PM_SLEEP_START:
        PMi_Work.status = PM_STATUS_START_SLEEP;
        PMi_TriggerBL = (u16)entry->arg[0];
        PMi_KeyPattern = (u16)entry->arg[1];
        PMi_DoSleep();
        break;

        //---- write register
    case SPI_PXI_COMMAND_PM_REG_WRITE:
        PMi_Work.status = PM_STATUS_WRITE_REGISTER;
        PMi_Work.regNumber = entry->arg[0];
        PMi_Work.param = entry->arg[1];
        PMi_SetRegister((u16)PMi_Work.regNumber, (u8)PMi_Work.param);
        SPIi_ReturnResult(SPI_PXI_COMMAND_PM_REG_WRITE, PM_RESULT_SUCCESS);
        break;

        //---- read register
    case SPI_PXI_COMMAND_PM_REG_READ:
        PMi_Work.status = PM_STATUS_READ_REGISTER;
        PMi_Work.regNumber = entry->arg[0];
        {
            u16     addr = (u16)PMi_Work.regNumber;

            SPIi_ReturnResult((u16)(SPI_PXI_COMMAND_PM_REG0VALUE + addr), PMi_GetRegister(addr));
        }
        break;

        //---- utility commands
    case SPI_PXI_COMMAND_PM_UTILITY:
        PMi_Work.status = PM_STATUS_UTILITY;
        PMi_Work.param = entry->arg[0];
        PMi_SwitchUtilityProc(PMi_Work.param);
        SPIi_ReturnResult(SPI_PXI_COMMAND_PM_UTILITY, PM_RESULT_SUCCESS);
        break;

        //---- LED blinking (from VBlank)
    case SPI_PXI_COMMAND_PM_SELF_BLINK:
        PMi_SetLED((PMLEDStatus)entry->arg[0]);
        break;

        //---- unknown
    default:
        SPIi_ReturnResult((u16)entry->process, SPI_PXI_RESULT_INVALID_COMMAND);
    }

    //---- exclusive control spi finished
    SPIi_ReleaseException(SPI_DEVICE_TYPE_PM);
}
