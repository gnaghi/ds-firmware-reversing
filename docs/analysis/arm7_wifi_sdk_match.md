# ARM7 WiFi functions ↔ SDK source (Marionea WL)

Identification of the reversed wireless functions of **arm7boot (Part 2)** by matching them with
the official source of the Mitsumi **WL** (wireless) driver.

## Reference SDK source

- **`D:\projets\programmation\DS\sdk\Marionea-2.81.00\WL\`** (standalone) — `src/`, `inc/`, `local_inc/`.
- Embedded variant: **`NitroSDK-3_2\add-ins\NitroWireless\Marionea-2.47.00\`** (complete ARM7 tree, ~1138 `.c`).
- This is the low-level driver of the DS WiFi NIC (baseband BBP, RF, MAC, buffer management,
  task queue, interrupt dispatch).

> Method: logical comparison between the raw decompilation `src/arm7/boot/user/wireless.c` and
> the WL source. **Every SDK name quoted below was verified as a real definition** at the given
> file/line. The *confidence* qualifies the pairing (which function = which function), not the
> existence of the name.

## Low level — NIC / baseband / RF / calibration (`WlNic.c`, `WaitLoop.c`, `Flash.c`)

| Reversed @addr | SDK name | SDK file | Confidence | Clue |
|---|---|---|---|---|
| Wl_WaitRfBusy @0x037fb0a8 | `WaitLoop_RfAccess` | WaitLoop.c:169 | high | timeout loop (10240), BUSY test on the RF status register |
| Wl_WaitBbBusy @0x037fb0ec | `WaitLoop_BbpAccess` | WaitLoop.c:141 | high | timeout loop (10240), BUSY test on the BBP status register |
| Wl_RfWrite @0x037fb0c8 | `RF_Write` | WlNic.c | high | writes 2×16 bits through RF_DAT/RF_CMD then WaitLoop_RfAccess |
| Wl_BbWrite @0x037fb10c | `BBP_Write` | WlNic.c | high | sets BBP_WDAT + WRITE command, waits BbpAccess |
| Wl_BbRead @0x037fb140 | `BBP_Read` | WlNic.c | high | READ command, waits BbpAccess, reads BBP_RDAT |
| crc16_update @0x037fb21c | `calc_NextCRC` | WlNic.c:4585 | high | **identical 16-word CRC16 table**, same nibble algorithm |
| Wl_InitBbpFromFlash @0x037fb188 | `InitBaseBand` | WlNic.c:3388 | high | loop 0..104 (105 = `bbpInitRegs`), BBP_Write from flash |
| verify_wifi_cal_crc @0x037fb274 | `FLASH_VerifyCheckSum` | Flash.c:45 | medium | reads checkSum/tableSize, calc_NextCRC loop |
| Wl_WakeUpRf @0x037fb324 | **— (not identified)** | — | low | 3 lines (register reset + calibrated delay) ≠ InitRF (full RF init) |
| wifi_load_calibration @0x037fb010 | *(orchestration)* `FLASH_VerifyCheckSum`→`InitBaseBand`→`InitRF` | — | high | chains CRC + BBP/RF init under a flag |
| Wl_RfWriteData @0x037fb16c | **— (not identified)** | — | low | ≠ RF_Write (already = Wl_RfWrite); distinct local RF function |
| Wl_ShutdownRf @0x037fb2dc | **— (not identified)** | — | low | 1 argument (RF type) ≠ WSetChannel (2 arguments, channel); firmware-local RF enable |
| Wl_ReadRfInitFromFlash @0x037fb1c8 | **— (to confirm)** | — | medium | reads 4 flash offsets 0x40–0x43 (rfInit fields) |

Related data tables (flash): `bbpInitRegs` (WlNic.c), `macInitRegs` (WlNic.c:64), `macTimingRegs`
(WlNic.c:103), `rfInit_channelDependData` (WlNic.c:1339).

## Task queue & buffers (`TaskMan.c`, `BufMan.c`, `WlCmdIf.c`)

| Reversed @addr | SDK name | SDK file | Confidence | Clue |
|---|---|---|---|---|
| Wl_TaskThread @0x037fb34c | `MainTaskRoutine` | TaskMan.c:136 | high | OS_ReceiveMessage loop, DisableIrqMask WIRELESS, dispatch |
| Wl_PostTask @0x037fb3c4 | `AddTask` | TaskMan.c:291 | high | task enqueue + OS_SendMessage |
| Wl_PopTask @0x037fb450 | `DeleteTask` | TaskMan.c:362 | high | task dequeue, priority/NextId handling |
| Wl_WaitAndProcessTask @0x037fb4a4 | `LowestIdleTask` | TaskMan.c:416 | high | OS_ReceiveMessage BLOCK + ExecuteMessage |
| Wl_ProcessRecvBlock @0x037fb4d4 | `ExecuteMessage` | TaskMan.c:501 | medium | processes the received block, AddTask REQUEST_CMD |
| Wl_EnqueueBlock @0x037fb500 | `AddHeapBuf` | BufMan.c:342 | high | linked enqueue Prev/Next, Count++, IRQ off |
| Wl_DequeueBlock @0x037fb550 | `DeleteHeapBuf` | BufMan.c:408 | high | dequeue, Head/Tail, Count--, Flag test |
| Wl_AllocAndEnqueueBlock @0x037fb5dc | `AllocateHeapBuf`(+`AddHeapBuf`) | BufMan.c:71 | high | OS_AllocFromHeap + enqueue |
| Wl_DequeueAndFreeBlock @0x037fb648 | `ReleaseHeapBuf` | BufMan.c:162 | high | dequeue + OS_FreeToHeap, BufID test |
| Wl_EnqueueRecvBlockGuarded @0x037fb6a0 | `MoveHeapBuf` | BufMan.c:238 | medium | dequeue + re-enqueue, IRQ off |
| Wl_InsertBlockIntoQueue @0x037fb6f0 | `NewHeapBuf` | BufMan.c:287 | high | linked insert, Count==0 test, Head/Tail |
| Wl_ProcessRequestCommand @0x037fb758 | `RequestCmdTask` | WlCmdIf.c:263 | high | command parsing, dispatch tables, Busy handling |
| Wl_SendRecvBlockMessage @0x037fb960 | `SendMessageToWmDirect` | WlCmdIf.c:564 | medium | OS_SendMessage + MoveHeapBuf on overflow |

Block structure (BufMan): `+0x00` Prev, `+0x04` Next, `+0x08` Flag, `+0x0A` BufID.

Since 2026-09-20 most of these functions recompile byte-exact from the copied Marionea sources
(`src/match/arm7boot/sdk/libwl_sp/`) and carry their canonical SDK name in Ghidra (`docs/progress.md`).

## MAC / interrupts / RX-TX (`WlIntr.c`, `WlIntrTask.c`, `RxCtrl.c`, `TxCtrl.c`, `WlNic.c`)

| Reversed @addr | SDK name | SDK file | Confidence | Clue |
|---|---|---|---|---|
| Wl_SetupMacMode @0x037fb9c8 | `WStart` | WlNic.c:2676 | high | starts the MAC according to the mode |
| Wl_ResetMacState @0x037fbda0 | `WSetDefaultParameters` | WlNic.c:1200 | high | reinitialises MAC registers/state (byte search 2026-09-20 says `WStop`) |
| Wl_SetPowerState @0x037fbe78 | `WSetPowerState` | WlNic.c:1586 | high | switches ACT/PS/SLEEP (byte search 2026-09-20 says `WSetStaState`) |
| Wl_DispatchMacInterrupts @0x037fbf30 | `WlIntr` | WlIntr.c:78 | high | W_ISR/W_IMR dispatcher (TBTT/TXEND/RXEND…) |
| Wl_HandlePreTbttInterrupt @0x037fc34c | `WlIntrPreTbtt` | WlIntr.c:173 | high | MISR_PRE_TBTT, beacon-lost check |
| Wl_HandleTbttInterrupt @0x037fc0ac | `WlIntrTbtt` | WlIntr.c:238 | high | MISR_TBTT, ActiveZone/ListenInterval |
| Wl_HandleConnPhaseInterrupt @0x037fc2f4 | `WlIntrActEnd` | WlIntr.c:455 | medium | end of active zone / connection phase |
| Wl_HandleTxEndInterrupt @0x037fc384 | `WlIntrTxEnd` | WlIntr.c:855 | high | MISR_TXEND (Beacon/MP/Data) |
| Wl_HandleMpTxInterrupt @0x037fc460 | `WlIntrMpEnd` | WlIntr.c:1054 | medium | MISR_MPEND (end of MultiPoll TX) |
| Wl_HandleRxEndInterrupt @0x037fc5d0 | `WlIntrRxEnd` | WlIntr.c:1099 | high | MISR_RXEND, circular RX buffer |
| Wl_ProcessRxBuffer @0x037fc7a8 | `WlIntrRxEndTask` | WlIntrTask.c | high | circular RX buffer processing (BNR/CUR) |
| Wl_WrapRxBufferOffset @0x037fcd7c | `AdjustRingPointer` | WlIntr.c:1177 | high | offset wrap in the circular RX buffer |
| Wl_SendMpReply @0x037fc99c | `RxMpFrame` / `RxMpAckFrame` | RxCtrl.c:321 / :635 | medium | MultiPoll reply (MP-KEY/MPACK) |
| Wl_FlushTxQueues @0x037fccc0 | `SetParentTbttTxq` | WlIntr.c (static) | exact | older form (no broadcast queue); calls ResetTxqPri twice |
| Wl_ConfigMacPhyByMode @0x037fd448 | `InitTxCtrl` | TxCtrl.c | exact | 2.60 code with the 2.47 TX_CTRL layout |
| Wl_ConfigTimingByMode @0x037fd6f0 | `InitRxCtrl` | RxCtrl.c | exact | 2.60 code without the final register resets |
| Wl_HandleTimingInterrupt @0x037fca5c | `WlIntrRfWakeup` | WlIntr.c:557 | high | RF wakeup interrupt handler (static, definition confirmed) |
| Wl_HandleBeaconInterrupt @0x037fc034 | **— (to confirm)** | WlIntr.c | low | beacon (probably inlined in WlIntr) |
| Wl_HandleBeaconMatchInterrupt @0x037fcadc | **— (to confirm)** | WlIntr.c | low | beacon match |
| Wl_PollAndSendMpReply @0x037fcd30 | **— (to confirm)** | WlIntrTask.c | medium | MP reply poll/wait |
| Wl_RxCheckPending @0x037fcd9c | **— (to confirm)** | RxCtrl.c | low | calls shared ARM9 code (thunk); byte search suggests `CheckKeyTxEnd`, not applied |
| Wl_RxNotifyArm9 @0x037fcde8 | **— (to confirm)** | — | low | notifies the ARM9 (IPC/thunk); byte search suggests `WlIntrTxBeaconTask`, not applied |

## WL naming conventions observed

- `WaitLoop_*`: register waits (Bbp/Rf). `BBP_Read/Write`, `RF_Read/Write`: low-level register access.
- `Init*`: `InitBaseBand`, `InitRF`, `InitMac` (boot orchestration).
- `FLASH_*`: calibration EEPROM/flash access (`FLASH_Read`, `FLASH_VerifyCheckSum`).
- `*HeapBuf`: buffer management (`Allocate/Release/Add/Delete/New/Move`).
- `*Task`: task queue (`AddTask`, `DeleteTask`, `MainTaskRoutine`, `LowestIdleTask`).
- `WlIntr*`: MAC interrupt handlers; `WlIntr*Task`: associated tasks.
- `W*` (WStart, WSetPowerState, WSetDefaultParameters): MAC/NIC control.
- Registers `MREG_*` / `W_*`, interrupt masks `MISR_*`.

## Status / remaining work

- ✅ Canonical names **applied** to `src/arm7/boot/arm7boot.sym.txt` (37 entries: high confidence +
  confirmed medium). Reversed `Wl_*` names kept in `src/arm7/boot/user/wireless.c`.
- **11 wireless functions not identified** (low confidence / no SDK match): `Wl_RfWriteData`,
  `Wl_ReadRfInitFromFlash`, `wifi_load_calibration` (orchestration, not a single WL function),
  `Wl_SendMpReply`, `Wl_FlushTxQueues`, `Wl_HandleBeaconInterrupt`, `Wl_HandleBeaconMatchInterrupt`,
  `Wl_PollAndSendMpReply`, `Wl_RxCheckPending`, `Wl_RxNotifyArm9`,
  `Wl_ConfigMacPhyByMode`/`Wl_ConfigTimingByMode` (configuration blocks driven by the
  `macInitRegs`/`macTimingRegs` tables, no dedicated function name). → close reading of
  RxCtrl/TxCtrl/WlIntrTask + ARM9 thunks needed.
- **Non-WiFi boot `FUN_`** (outside WL) — named **descriptively** (no SDK match):
  - `FUN_037fa96c` → `boot_GetBiosProcs` (was `boot_ComputeSyncSeed`): SWI 0x1D = BIOS `GetFuncp4IPL2`,
    returns the BIOS `CardIntr`/`CalledFormIPL2`/`SetPause2Agb` XOR-masked (confirmed by the boot ROM source).
  - `FUN_037fe9ac` → `boot_CallIndirectVector`: generic indirect-call trampoline.
