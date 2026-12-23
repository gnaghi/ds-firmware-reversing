/* arm7boot (Part 2) -- user/rtc.c  [USER FIRMWARE CODE (to be RECONSTRUCTED)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void rtc_init_status_regs(void)

{
  ushort local_8 [4];

  RTCi_ReadRawStatus2(local_8);
  local_8[0] = local_8[0] & 0xfff0 | 0x44;
  RTCi_WriteRawStatus2(local_8);
  RTCi_WriteRawAlarm1(DAT_037fac4c);
  RTCi_WriteRawAlarm2(DAT_037fac4c);
  local_8[0] = local_8[0] & 0xffb0;
  RTCi_WriteRawStatus2(local_8);
  return;
}

