"""Second translation pass: French plate segments without accents (arm7boot)."""
import re, os
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
S = os.path.dirname(os.path.abspath(__file__)) + '/'
MANUAL = {
 "Configure STATUS2 (bits 0x44 = INT1 mode steady/alarm1), efface les deux registres d'alarme, puis remet a zero les bits d'interruption de STATUS2.  [src: rtc.c]":
 "Configures STATUS2 (bits 0x44 = INT1 alarm mode + INT2), clears both alarm registers, then clears the STATUS2 interrupt bits.  [src: rtc.c]",
 "Active l'etage RF (radio).": "Enables the RF front end (radio).",
 "OS_EnableIrqMask(intr) (NitroSDK os_interrupt.c) : IME off (DAT_037fdab4=reg_IME 0x04000208), prep=reg_IE (DAT_037fdab8=0x04000210), reg_IE |= intr, IME restore, retourne l'ancien IE.":
 "OS_EnableIrqMask(intr) (NitroSDK os_interrupt.c): IME off (DAT_037fdab4=reg_IME 0x04000208), prep=reg_IE (DAT_037fdab8=0x04000210), reg_IE |= intr, IME restore, returns the previous IE.",
 "boot_ClearSyncState -- Remet a zero les deux mots de synchronisation IPC.": "boot_ClearSyncState -- Zeroes the two IPC synchronisation words.",
 "arm7_init_subsystems -- Agregateur d'init : enchaine OS_InitArena, PXI_Init, boot_InitMsgQueueOnce, boot_ClearSyncState, OS_InitTick, OS_InitAlarm, OS_InitThread, boot_InitBufferOnce.":
 "arm7_init_subsystems -- Init aggregator: chains OS_InitArena, PXI_Init, boot_InitMsgQueueOnce, boot_ClearSyncState, OS_InitTick, OS_InitAlarm, OS_InitThread, boot_InitBufferOnce.",
 "boot_CallIndirectVector -- Trampoline generique : appel indirect via un pointeur de fonction (pas de correspondance SDK unique ; nom descriptif).":
 "boot_CallIndirectVector -- Generic trampoline: indirect call through a function pointer (no single SDK match; descriptive name).",
 "Callback d'alarme (sequenceur sonore) : declenche l'evenement temporise.": "Alarm callback (sound sequencer): fires the timed event.",
 "commande READ (0x03) + 3 oct. adresse.  [src: spi.c]": "READ command (0x03) + 3 address bytes.  [src: spi.c]",
 "registre PMIC 0 (controle).  [src: pm.c]": "PMIC register 0 (control).  [src: pm.c]",
 "Lit un registre PMIC : envoie (reg": "Reads a PMIC register: sends (reg",
 "0x80), puis lit l'octet.  [src: pm.c]": "0x80), then reads the byte.  [src: pm.c]",
 "Commandes utilitaires de gestion d'alimentation (backlight, ampli son...).  [src: pm.c]": "Power-management utility commands (backlight, sound amplifier...).  [src: pm.c]",
 "Helper compilateur : multiplication 64 bits.": "Compiler helper: 64-bit multiplication.",
 "Helper compilateur : decalage a gauche 64 bits.": "Compiler helper: 64-bit left shift.",
 "Helper compilateur : division signee 32 bits.": "Compiler helper: 32-bit signed division.",
 "Helper compilateur : decalage a droite non signe 64 bits.": "Compiler helper: 64-bit unsigned right shift.",
 "Trampoline d'appel indirect (bx via r5).": "Indirect-call trampoline (bx through r5).",
}
def tr(s):
    if s in MANUAL: return MANUAL[s]
    m = re.match(r'^Sous-systeme sonore \(SDK SOUND\) : (.*)$', s)
    if m: return 'Sound subsystem (SDK SOUND): ' + m.group(1)
    m = re.match(r'^Sequenceur sonore \(interne\) : (.*)$', s)
    if m: return 'Sound sequencer (internal): ' + m.group(1)
    return s
FR = re.compile(r"Sous-systeme|Sequenceur|Helper compilateur|Trampoline d'|commande READ|registre PMIC|Lit un registre|puis lit|Commandes utilitaires|Active l'|efface les|Remet a zero|Agregateur|Trampoline generique|Callback d'alarme|retourne l'ancien")
out = []
for l in open(f'{ROOT}/tools/progress/ghidra_funcs_arm7boot.tsv', encoding='utf-8', errors='replace'):
    c = l.rstrip('\n').split('\t')
    if len(c) < 6 or not c[5]: continue
    segs = c[5].split(' | ')
    new = [tr(s) for s in segs]
    if new != segs:
        joined = ' | '.join(new)
        if FR.search(joined): print('still French:', c[0], joined[:100])
        out.append(f'{c[0]}\t{joined}')
open(S + 'plates_en2_arm7boot.tsv', 'w', encoding='utf-8').write('\n'.join(out) + '\n')
print(len(out), 'plates to rewrite')
