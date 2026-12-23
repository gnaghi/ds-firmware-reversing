/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_SetMPFrequency.c

  nioufw: reconstruction for phase 1 matching. This unit existed from 2004/09/13
  (Makefile revision 1.32, "WM_SetMPFrequency added") until 2005/11/24, when it was
  merged into req_SetMPParameter.c; no source of it is available. Written from the
  firmware code (ARM7 GUI part, 0x02304934) and the NITRO SDK 2.0RC3 component
  mongoose_sub.nef (ARM build of the same function).
 *---------------------------------------------------------------------------*/
#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetMPFrequency

  Description:  Sets the number of MP communications per picture frame.

  Arguments:    msg - data received from WM9 through the FIFO
                      (msg[1]: frequency, 0 means the maximum of 16).

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_SetMPFrequency(OSMessage msg)
{
    u32    *buf = (u32 *)msg;
    WMStatus *status = WMSP_GetSystemWork()->wm7buf->status;
    u16     freq;
    OSIntrMode e;

    freq = (u16)buf[1];
    if (freq == 0)
    {
        freq = 16;
    }

    e = OS_DisableInterrupts();
    status->mp_freq = freq;
    if (status->mp_count > freq)
    {
        status->mp_count = freq;
    }
    (void)OS_RestoreInterrupts(e);

    {
        WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_SET_MP_FREQ;
        cb->errcode = WM_ERRCODE_SUCCESS;
        WMSP_ReturnResult2Wm9((void *)cb);
    }
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
