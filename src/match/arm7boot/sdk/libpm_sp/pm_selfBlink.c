/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi - pm
  File:     pm_selfBlink.c

  Copyright 2003-2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_selfBlink.c,v $
  Revision 1.10  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.9  2004/09/10 09:38:12  yada
  can specify blink resolution. add PM_LED_PATTERN_WIRELESS

  Revision 1.8  2004/09/09 10:03:20  yada
  only arrange comment

  Revision 1.7  2004/09/09 09:54:27  yada
  add blink pattern

  Revision 1.6  2004/09/06 13:08:42  terui
  SPI処理予約方式の実装に伴う修正。

  Revision 1.5  2004/08/26 11:40:37  yada
  fix a little

  Revision 1.4  2004/08/26 08:14:03  yada
  reduce LED access time

  Revision 1.3  2004/08/24 05:15:16  yada
  change function name.  become PM_SetLEDPattern(), PM_GetLEDPattern().

  Revision 1.2  2004/08/24 02:44:17  ooe
  LED点滅パターンを追加

  Revision 1.1  2004/08/23 07:50:22  yada
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include <nitro/pxi.h>
#include <nitro/exi.h>
#include <nitro/spi.h>
#include <nitro/spi/common/type.h>
#include <nitro/spi/common/pm_common.h>
#include "../include/spi_sp.h"
#include "../include/pm_sp.h"
#include "../include/pm_pmic.h"
#include "../include/pm_utility.h"
#include "../include/pm_selfBlink.h"

//----------------------------------------------------------------
//---- blink pattern data
PMiBlinkPatternData PMi_BlinkPatternData[] = {
//    0-3 
//    { 0xffffffffffffffff, 32, 1 }, // PM_LED_PATTERN_NONE
//    { 0xffffffffffffffff, 32, 1 }, // PM_LED_PATTERN_BLINK_LOW
//    { 0xffffffffffffffff, 32, 1 }, // PM_LED_PATTERN_BLINK_HIGH
//    { 0xffffffffffffffff, 32, 1 }, // PM_LED_PATTERN_ON
    {0xaa00000000000000, 8, 1}
    ,                                  // PM_LED_PATTERN_BLINK1
    {0xcc00000000000000, 8, 1}
    ,                                  // PM_LED_PATTERN_BLINK2
    {0xe380000000000000, 12, 1}
    ,                                  // PM_LED_PATTERN_BLINK3
    {0xf0f0000000000000, 16, 1}
    ,                                  // PM_LED_PATTERN_BLINK4
    {0xf83e000000000000, 20, 1}
    ,                                  // PM_LED_PATTERN_BLINK5
    {0xfc00000000000000, 12, 1}
    ,                                  // PM_LED_PATTERN_BLINK6
    {0xff00000000000000, 16, 1}
    ,                                  // PM_LED_PATTERN_BLINK8
    {0xffc0000000000000, 20, 1}
    ,                                  // PM_LED_PATTERN_BLINK10
    {0xff00000000000000, 32, 1}
    ,                                  // PM_LED_PATTERN_PATTERN1
    {0xff00ff0000000000, 32, 1}
    ,                                  // PM_LED_PATTERN_PATTERN2
    {0xffffff0000000000, 32, 1}
    ,                                  // PM_LED_PATTERN_PATTERN3
    {0xc300000000000000, 40, 2}
    ,                                  // PM_LED_PATTERN_WIRELESS
};
#define PMi_SKIP_PATTERN        4

//---- counter for blink
static u32 PMi_BlinkCounter = 0;

//---- current blink pattern
PMLEDPattern PMi_BlinkPatternNo = PM_LED_PATTERN_NONE;

/*---------------------------------------------------------------------------*
  Name:         PM_SelfBlinkProc

  Description:  procedure called at each frame for self blink.

  Arguments:    None

  Returns:      None
 *---------------------------------------------------------------------------*/
void PM_SelfBlinkProc(void)
{
    PMiBlinkPatternData *p;
    PMLEDStatus nextStatus = PMi_GetLEDStatus();

    //---- LED status not set yet
    if (PMi_BlinkPatternNo == PM_LED_PATTERN_NONE)
    {
        //---- reserve setting LED status doing.
        if (SPIi_SetEntry
            (SPI_DEVICE_TYPE_PM, SPI_PXI_COMMAND_PM_SELF_BLINK, 1, (u32)PM_LED_PATTERN_ON))
        {
            PM_SetLEDPattern(PM_LED_PATTERN_ON);
        }
        return;
    }
    //---- LED status is primitive
    else if (PMi_BlinkPatternNo < PMi_SKIP_PATTERN)
    {
        if (PMi_GetLEDStatus() != (PMLEDStatus)PMi_BlinkPatternNo)
        {
            //---- reserve setting LED status doing
            (void)SPIi_SetEntry(SPI_DEVICE_TYPE_PM, SPI_PXI_COMMAND_PM_SELF_BLINK, 1,
                                (u32)PMi_BlinkPatternNo);
        }
        return;
    }

    //---- get LED status according to blink pattern data
    p = &PMi_BlinkPatternData[PMi_BlinkPatternNo - PMi_SKIP_PATTERN];
    if (p->pattern & (0x8000000000000000 >> (PMi_BlinkCounter / p->patternResolution)))
    {
        nextStatus = PM_LED_ON;
    }
    else
    {
        nextStatus = PM_LED_BLINK_LOW;
    }
    PMi_BlinkCounter++;
    if (PMi_BlinkCounter >= p->patternSize * p->patternResolution)
    {
        PMi_BlinkCounter = 0;
    }

    //---- switch LED
    if (nextStatus != PMi_GetLEDStatus())
    {
        //---- reserve setting LED status doing
        (void)SPIi_SetEntry(SPI_DEVICE_TYPE_PM, SPI_PXI_COMMAND_PM_SELF_BLINK, 1, (u32)nextStatus);
    }
}

/*---------------------------------------------------------------------------*
  Name:         PM_SetLEDPattern

  Description:  set self blink pattern

  Arguments:    pattern: self blink pattern

  Returns:      None
 *---------------------------------------------------------------------------*/
void PM_SetLEDPattern(PMLEDPattern pattern)
{
    if (pattern > PM_LED_PATTERN_MAX)
    {
        return;
    }

    PMi_BlinkPatternNo = pattern;
    PMi_BlinkCounter = 0;
}

/*---------------------------------------------------------------------------*
  Name:         PM_GetLEDPattern

  Description:  get current self blink pattern

  Arguments:    None

  Returns:      current self blink pattern
 *---------------------------------------------------------------------------*/
PMLEDPattern PM_GetLEDPattern(void)
{
    return PMi_BlinkPatternNo;
}
