/*
 * fw_wifi.h  --  ARM7 wireless (WiFi) driver of the firmware (Part 2, interface).
 *
 * The firmware WiFi code corresponds to the Mitsumi WL driver (Marionea).
 * Function names follow the current Ghidra export
 * (tools/progress/ghidra_funcs_arm7boot.tsv) and kameware/docs/spec/09_wifi.md
 * section 9.13.3, which corrected the stale, shifted names used before.
 *
 * Calls into Part 4 (WL driver code running from main memory at
 * 0x0230xxxx) go through linker veneers; they are declared with their
 * Part 4 names (tools/progress/ghidra_funcs_arm7gui.tsv).
 * MAC/BB/RF register accesses go through MREG_* (spec 09 section 9.2.2).
 */
#ifndef FW_WIFI_H
#define FW_WIFI_H

#include "fw_os.h"
#include "fw_hw.h"

/* ---- Low-level NIC: baseband (BBP) / RF / waits / calibration ---- */
u32  WaitLoop_RfAccess(void);              /* orig Wl_WaitRfBusy   */
u32  WaitLoop_BbpAccess(void);             /* orig Wl_WaitBbBusy   */
void RF_Write(u32 data);                   /* orig Wl_RfWrite      */
u32  BBP_Write(u32 adrs, u32 data);        /* orig Wl_BbWrite      */
u32  BBP_Read(u32 adrs);                   /* orig Wl_BbRead       */
void Wl_RfWriteData(int data);             /* (firmware local)     */
void InitBaseBand(void);                   /* orig Wl_InitBbpFromFlash */
void Wl_ReadRfInitFromFlash(void *dst);    /* (firmware local)     */
u16  calc_NextCRC(u8 data, u16 total);     /* orig crc16_update    */
u32  boot_CheckWifiCalibrationCrc(void);   /* @ 0x037FB274         */
void Wl_ShutdownRadio(int rfType);         /* @ 0x037FB2DC (Ghidra: Wl_ShutdownRf)           */
void Wl_WakeUpRadio(void);                 /* @ 0x037FB324 (Ghidra: Wl_WakeUpRf)  */
BOOL boot_LoadWifiCalibration(void);       /* @ 0x037FB010         */

/* ---- Task queue / buffers / command interface ---- */
void MainTaskRoutine(void *arg);           /* @ 0x037FB34C */
void AddTask(s32 priority, u32 taskId);    /* @ 0x037FB3C4 */
u32  DeleteTask(u32 priority);             /* @ 0x037FB450 */
void LowestIdleTask(void);                 /* @ 0x037FB4A4 */
void ExecuteMessage(OSMessage *msg);       /* @ 0x037FB4D4 */
u32  NewHeapBuf(void *list, void *buf);    /* @ 0x037FB500: unchecked insert, stamps ID */
u32  DeleteHeapBuf(void *list, void *buf); /* @ 0x037FB550 */
void *AllocateHeapBuf(u32 list, int size); /* @ 0x037FB5DC */
int  ReleaseHeapBuf(u32 list, void *buf);  /* @ 0x037FB648 */
int  MoveHeapBuf(u32 fromList, u32 toList, int buf); /* @ 0x037FB6A0 */
u32  AddHeapBuf(void *list, void *buf);    /* @ 0x037FB6F0: checked insert */
void RequestCmdTask(void);                 /* @ 0x037FB758 */
void SendMessageToWmDirect(u32 list, void *buf); /* @ 0x037FB960 */

/* ---- MAC: start / stop / station state / TX-RX set-up ---- */
void WStart(void);                         /* @ 0x037FB9C8 */
void WStop(void);                          /* @ 0x037FBDA0 (was WSetDefaultParameters) */
void WSetStaState(u32 state);              /* @ 0x037FBE78 (was WSetPowerState)        */
void InitTxCtrl(void);                     /* @ 0x037FD448 (was Wl_ConfigMacPhyByMode) */
void InitRxCtrl(void);                     /* @ 0x037FD6F0 (was Wl_ConfigTimingByMode) */

/* ---- MAC interrupts (dispatch order of WlIntr, spec 09 section 9.8) ---- */
void WlIntr(void);                         /* @ 0x037FBF30 */
void WlIntrStartTx(void);                  /* @ 0x037FCA5C bit 7  */
void WlIntrStartRx(void);                  /* @ 0x037FCADC bit 6  */
void WlIntrPreTbtt(void);                  /* @ 0x037FC034 bit 15 */
void WlIntrTbtt(void);                     /* @ 0x037FC0AC bit 14 */
void WlIntrActEnd(void);                   /* @ 0x037FC2F4 bit 13 */
void WlIntrTxErr(void);                    /* @ 0x037FC384 bit 3  */
void WlIntrRxCntup(void);                  /* @ 0x037FC460 bit 2  */
void WlIntrRxEnd(void);                    /* @ 0x037FC7A8 bit 0  */
void WlIntrCntOvf(void);                   /* @ 0x037FC34C bits 4/5 */
void WlIntrTxEnd(void);                    /* @ 0x037FC5D0 bit 1  */
/* MP-end processing: flag 0 = work-around timer, 1 = interrupt, 2 = TX end. */
void WlIntrMpEnd(u32 flag);                /* @ 0x037FC99C bit 12 */

void SetParentTbttTxq(void);               /* @ 0x037FCCC0 */
void MacBugTxMp(void);                     /* @ 0x037FCD30 */
u32  AdjustRingPointer(u32 offset);        /* @ 0x037FCD7C */
u32  CheckKeyTxEnd(void);                  /* @ 0x037FCD9C */
void WlIntrTxBeaconTask(void);             /* @ 0x037FCDE8 */

/* TODO (spec 09 section 9.13.3, "missing"): WlIntrTxEndTask @ 0x037FCE44,
 * WlIntrRxEndTask @ 0x037FCF98, WlIntrMpEndTask @ 0x037FD288 and
 * TakeoutRxFrame @ 0x037FD3E0 are not implemented: the spec describes their
 * role (sections 9.5.3, 9.8, 9.11) but not their behaviour in enough detail. */

/* ---- Part 4 WL driver functions reached through veneers ---- */
void RND_init(u32 seed1, u32 seed2);                 /* 0x0230515C */
void WL_WriteByte(int address, u32 value);           /* 0x023051A4 */
void ClearTimeOut(void);                             /* 0x02305358 */
void SetupUsTimeOut(u32 microseconds, void (*callback)(void)); /* 0x02305370 */
void ClearPeriodicTimeOut(void);                     /* 0x02305468 */
void SetupPeriodicTimeOut(u32 milliseconds, void (*callback)(void)); /* 0x02305480 */
void WUpdateCounter(void);                           /* 0x02305958 */
void WEnableTmpttPowerSave(void);                    /* 0x02305D00 */
void WDisableTmpttPowerSave(void);                   /* 0x02305D24 */
void WWakeUp(void);                                  /* 0x02305DC8 */
void WShutdown(void);                                /* 0x02305E30 */
void WSetForcePowerState(u32 state);                 /* 0x02305E84 */
void WSetPowerState(u32 state);                      /* 0x02305E90 */
void WIntervalTimer(void);                           /* 0x02305408 */
void WlIntrRfWakeup(void);                           /* 0x02306E3C bit 11 */
void InitCAM(void);                                  /* 0x02306EE0 */
void WaitLoop_Rxpe(void);                            /* 0x02307810 */
void ReleaseAllWlHeapBuf(void);                      /* 0x02304C4C */
void SetFatalErr(u32 error);                         /* 0x02304F18 */
void WCheckTxBuf(void);                              /* 0x02304F50 */
int  CheckKeyTxEndMain(int keyQueue);                /* 0x02306DB0 */
void MultiPollRevicedClearSeq(void);                 /* 0x02306DF4 */
void MLME_IssueBeaconSendIndication(void);           /* 0x023079D4 */
void IntrCarrierSuppresionSignal(void);              /* 0x02308C50 */
void UpdateGameInfoElement(void);                    /* 0x02309FD0 */
void MakeBeaconFrame(void);                          /* 0x0230A0B4 */
void StopBeaconFrame(void);                          /* 0x0230A398 */
void StartBeaconFrame(void);                         /* 0x0230A3B4 */
void DeleteAllTxFrames(void);                        /* 0x0230A520 */
void ResetTxqPri(u32 queue);                         /* 0x0230A6A4 */
void InitApList(void);                               /* 0x0230D1C8 */

#endif /* FW_WIFI_H */
