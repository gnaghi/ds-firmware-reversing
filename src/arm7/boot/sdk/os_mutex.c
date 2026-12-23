/* arm7boot (Part 2) -- sdk/os_mutex.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


OSMutex * OSi_DequeueHead(OSThread *thread)

{
  undefined *puVar1;
  OSMutex *pOVar2;

  pOVar2 = (OSMutex *)(thread->link).pPrev;
  puVar1 = (pOVar2->link).pNext;
  if (puVar1 == (undefined *)0x0) {
    (thread->link).pNext = (undefined *)0x0;
  }
  else {
    *(undefined4 *)(puVar1 + 0xc) = 0;
  }
  (thread->link).pPrev = puVar1;
  return pOVar2;
}

