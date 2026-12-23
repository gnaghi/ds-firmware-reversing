/* nioufw: build switches of the firmware WL driver (both ARM7 parts). The driver predates every Marionea
   source available (2.47 .. 2.81): it is close to 2.47, with these differences from the 2.60 sources used
   here (established 2026-10-02 against the binaries):
   NIOUFW_WL_OLD_CAM        : CAM_MAN without NotSetTIM/dmm (12 bytes); NotSetTIM is a separate variable
   NIOUFW_WL_TXCTRL_LAYOUT  : 1 = 2.47 TX_CTRL (MyBitmap before BkKeyIn, trailing rsv, 0xB4 bytes);
                              0 = 2.60 layout, 2 = rejected trial
   NIOUFW_WL_OLD            : older code forms (2.47 bodies, no DCF/RX last-address registers, single
                              frame lifetime, no "other elements" in ELEMENT_CHECKER, ...)
   NIOUFW_WL_NO_NULLKEYMODE : no PARAMSET/PARAMGET NullKeyMode command
   SDK_SMALL_BUILD_WL       : small build (RequestCmdTask has no PARAMGET2 table)
   SDK_SIMPLE_DIAG_WL       : simple diagnostics (Diag.c: 5 MAC registers, one memory pattern)
   The DMA copies (no SDK_CPU_COPY_WL) are set in the private nitro/wm/ARM7/wm_sp.h. */
#ifndef NIOUFW_WL_H_
#define NIOUFW_WL_H_
#define NIOUFW_WL_OLD_CAM
#define NIOUFW_WL_OLD
#define NIOUFW_WL_NO_NULLKEYMODE
#ifndef SDK_SMALL_BUILD_WL
#define SDK_SMALL_BUILD_WL
#endif
#ifndef SDK_SIMPLE_DIAG_WL
#define SDK_SIMPLE_DIAG_WL
#endif
#define NIOUFW_WL_TXCTRL_LAYOUT 1
#endif
