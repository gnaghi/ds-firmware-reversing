/* nioufw: NitroSDK 3.2 pm_pmic.c; the 2.0 library does not switch the SPI to the TP mode before a PMIC command
   (SDK_VERSION_MAJOR < 3). */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraties - spi - pm
  File:     pm_pmic.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_pmic.c,v $
  Revision 1.8  2006/08/29 04:23:04  okubata_ryoma
  PM のコマンド発行時には CS が常に HIGH な状態になるよう修正

  Revision 1.7  2006/01/18 02:12:27  kitase_hirotake
  do-indent

  Revision 1.6  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.5  2004/09/06 13:07:36  terui
  Delete #include "spi.h"

  Revision 1.4  2004/08/07 07:03:15  yada
  arrange include

  Revision 1.3  2004/08/05 05:57:04  yada
  only arrange spacing

  Revision 1.2  2004/08/03 08:40:00  yada
  fix baudrate to default value

  Revision 1.1  2004/07/29 08:58:27  yada
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include "../include/pm_pmic.h"
#include <nitro/pxi.h>
#include <nitro/spi.h>
#include "spi_sp.h"

static void PMi_ChangeSpiMode(SPITransMode continuous);

//================================================================================
static void PMi_ChangeSpiMode(SPITransMode continuous)
{
    reg_SPI_SPICNT = (u16)((0x0001 << REG_SPI_SPICNT_E_SHIFT) |
                           (0x0000 << REG_SPI_SPICNT_I_SHIFT) |
                           (SPI_COMMPARTNER_PMIC << REG_SPI_SPICNT_SEL_SHIFT) |
                           (continuous << REG_SPI_SPICNT_MODE_SHIFT) |
                           (0x0000 << REG_SPI_SPICNT_BUSY_SHIFT) |
                           (PM_BAUDRATE_PMIC_DEFAULT << REG_SPI_SPICNT_BAUDRATE_SHIFT));
}


//================================================================================
//        PMIC ACCESS
//================================================================================
/*---------------------------------------------------------------------------*
  Name:         PMi_SetRegister

  Description:  set value to PMIC register

  Arguments:    reg      : PMIC register (0-3)
                data     : value to be written

  Returns:      None
 *---------------------------------------------------------------------------*/
void PMi_SetRegister(u16 reg, u8 data)
{
    SPI_Wait();
    
    /* PM コマンド発行中に割り込みが発生してコマンドが混合されてしまうと PM が誤動作する可能性があるため
       PM コマンド発行前には必ず CS を HIGH にするため、Mode を一旦 TP に変更します。(EEPROM でも良い)
       なお、コマンドの割り込みは SND_BeginSleep 関数でのみ発生する可能性があります。 */
/* nioufw: the 2.0 library does not raise CS through the TP mode */

    PMi_ChangeSpiMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_SendWait((u8)(reg | (PMIC_REG_WRITE & PMIC_REG_OP_MASK) << PMIC_REG_OP_SHIFT));

    PMi_ChangeSpiMode(SPI_TRANSMODE_1BYTE);
    SPI_Send(data);
}

/*---------------------------------------------------------------------------*
  Name:         PMi_GetRegister

  Description:  get value from PMIC register

  Arguments:    reg      : PMIC register (0-3)

  Returns:      value which is read from specified PMIC register
 *---------------------------------------------------------------------------*/
u8 PMi_GetRegister(u16 reg)
{
    u8      data;
    SPI_Wait();
    
    /* PM コマンド発行中に割り込みが発生してコマンドが混合されてしまうと PM が誤動作する可能性があるため
       PM コマンド発行前には必ず CS を HIGH にするため、Mode を一旦 TP に変更します。(EEPROM でも良い)
       なお、コマンドの割り込みは SND_BeginSleep 関数でのみ発生する可能性があります。 */
/* nioufw: the 2.0 library does not raise CS through the TP mode */

    PMi_ChangeSpiMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_SendWait((u8)(reg | (PMIC_REG_READ & PMIC_REG_OP_MASK) << PMIC_REG_OP_SHIFT));

    PMi_ChangeSpiMode(SPI_TRANSMODE_1BYTE);
    data = (u8)SPI_DummyWaitReceive();
    return data;
}

//================================================================================
//        PMIC BIT CONTROL
//================================================================================
/*---------------------------------------------------------------------------*
  Name:         PMi_SetControl

  Description:  set control bit to PMIC

  Arguments:    sw : bits to set

  Returns:      None
 *---------------------------------------------------------------------------*/
void PMi_SetControl(u8 sw)
{
    u8      data;
    data = PMi_GetRegister(REG_PMIC_CTL_ADDR);
    data |= sw;
    PMi_SetRegister(REG_PMIC_CTL_ADDR, data);
}

/*---------------------------------------------------------------------------*
  Name:         PMi_ResetControl

  Description:  reset control bit to PMIC

  Arguments:    sw : bits to reset

  Returns:      None
 *---------------------------------------------------------------------------*/
void PMi_ResetControl(u8 sw)
{
    u8      data;
    data = PMi_GetRegister(REG_PMIC_CTL_ADDR);
    data &= ~sw;
    PMi_SetRegister(REG_PMIC_CTL_ADDR, data);
}
