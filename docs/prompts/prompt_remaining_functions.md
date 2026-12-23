# Session prompt — the functions still not byte-exact (phase 1)

Copy the block below as the first message of a new Claude Code session opened in
`D:\projets\programmation\DS\firmware\nioufw`.

---

Projet nioufw (firmware DS). Lis d'abord `CLAUDE.md`, `docs/method/session_handoff.md`,
`docs/method/partial_matches.md` et la mémoire projet. Ta tâche : **rendre identiques à l'octet les fonctions
qui restent** dans les deux parts ARM9 (ARM7 boot et ARM7 GUI sont à 100 %). Travaille en autonomie,
fonction par fonction, sans me demander de validation ; point d'étape en français à la fin de chaque
lot. Code et docs en anglais, noms de variables parlants (règle de `CLAUDE.md`).

## État de départ (2026-10-03)

> Mis à jour le 2026-10-03 au soir : ARM9 boot 94,4 % (822/832), ARM9 GUI 95,1 % (846/857). La liste
> à jour des fonctions ouvertes est la dernière section de `docs/method/partial_matches.md` ; le tableau
> ci-dessous est l'état de début de session.

ARM9 GUI 94,2 % (839/857), ARM9 boot 91,7 % (812/832). Restent :

**ARM9 GUI (`src/match/arm9gui/user/`)** — diff = octets de code différents :
| Fonction | Unité | Diff | Piste connue |
|---|---|---|---|
| `acsign_sha1_block` 0x0236F6BC | gui_acsign_sha1.c | grand | SHA-1 roulé ; l'original garde des temporaires sur la pile (emplacements différents par boucle : fonctions `inline` ou variables locales par bloc ?) ; F calculé en premier, puis `E + W + K`, puis `ROTL(A,5)` |
| `BN_mod_exp_mont` 0x0236CD18 | gui_acsign_bn.c | 5 | emplacements de pile 64/68 inversés (temporaire `top * 4` de la boucle des puissances / `scratchWords`) |
| `acsign_digest` | gui_acsign.c | 53 | `hashes + 20/40` calculés à l'exécution |
| `wm_set_member_mac`, `wm_port_callback`, `xfer_send_data_chunk` | gui_wm.c | 221 / 42 / 3 | voir partial_matches.md |
| `FUN_02364f5c`, `FUN_023640b4` | gui_chat_log.c | 390 / 137 | emplacements de pile des `MI_CpuClearFast`, compteur en r7 |
| `FUN_023663b0` | gui_chat_room.c | 60 | |
| `FUN_02366fe4` | gui_chat_net.c | 3 | ordre des blocs de `join ? 0 : 1` |
| `FUN_0236240c` | gui_chat_rooms.c | 64 | |
| `draw_single_tile` | gui_chat_draw.c | 26 | |
| `kbd_func` | gui_keyboard.c | 75 | |
| `FUN_02360e34` | gui_melody.c | 34 | |
| `dslite_func`, `dslite_clock_ctrl` | gui_dslite.c | 55 / 14 | base du tableau et décalage `i*48` gardés dans deux registres |
| `language_save` | gui_language.c | 36 | ordre de chargement des littéraux |
| `alarm_helper` | gui_alarm.c | 3 | ordre des blocs de `x ? 0 : 1` (toutes les formes C testées, compilateurs 1.2/base, b56, sp2 essayés) |

**ARM9 boot (`src/match/arm9boot/user/`)** : PARTIAL `gui_display_init` (boot_screen.c, 9),
`FUN_02321abc` (boot_screen_cell.c, b56), `FUN_02321ba8` (boot_screen.c), `FUN_02322e08`
(boot_calendar.c, b56), `FUN_023233ec` (boot_dialog.c, 5), `FUN_0232373c` (boot_obj.c, 38) ; TODO
`FUN_023244d4` (boot_draw.c, 25), `FUN_02325840` (boot_info.c, 12), `FUN_023285e4` (boot_agb.c, 44),
`FUN_02328da0` / `FUN_02328e84` / `FUN_02328f04` (boot_font.c, 19 / 25 / 81), et `FUN_02324c70`,
`FUN_023264ec`, `FUN_02326e8c`, `FUN_02329234`, `FUN_0232d164`, `FUN_0232d4a8`, `FUN_0232e014`
(candidat SDK `SND_SetChannelPan`), `FUN_0232e500` (candidat `SND_CommandInit`) dont la définition
n'a pas été trouvée sous ce nom dans les unités (vérifier si elles sont écrites ailleurs, sous un autre
nom ou en asm, sinon les écrire).

## Méthode

1. `python tools/match/asmdiff.py --part P unit.c FUNC` : diff nettoyé (sauts, pool, appels masqués) ;
   `--regs` masque les registres (si plus rien ne diffère : problème d'allocation seulement).
2. Allocation des registres ou des emplacements de pile seulement → **ordre des déclarations**
   (`python tools/match/perm_decls.py --part P unit.c FUNC --max 120 --apply`, au premier plan, une
   fonction à la fois) ; nombre d'utilisations d'une variable (une réaffectation `p = base;` de plus
   peut lui donner un registre prioritaire).
3. Ordre des blocs → forme du `if` (`if (err) {…; return;}` vs `if (!err) {…} else {…}`), boucle à
   test en tête/en pied (`-opt space` / `-opt speed`), ordre des `case` (`reorder_cases.py`,
   `perm_cases.py`), `<= 15` vs `< 16`.
4. Ordre des chargements → ordre des opérandes, variable locale lue avant le calcul, `volatile` sur
   les données modifiées par interruptions/callbacks.
5. Options de compilation par unité (`nioufw-flags`, `nioufw-cc: 2004/b56`, `NIOUFW_FLAGS`/`NIOUFW_CC`
   pour tester) ; une fonction à options différentes peut être déplacée dans sa propre unité.
6. Codes de bibliothèque sans source : comparer avec la version la plus proche du SDK (désassembler
   l'objet du `.a`, `tools/match/objmatch.py`, `arsweep.py`) — c'est ainsi que `BN_mod_exp_mont`,
   les WM/MB anciens (`sdk/libwm_old`, `sdk/libmb_old`) et les `BN_*` ont été retrouvés.
7. Limiter l'effort : si une fonction ne bouge plus après ~10 variantes raisonnées, noter les pistes
   dans `docs/method/partial_matches.md` et passer à la suivante.

## Après chaque fonction réglée

- `python tools/match/mark_rows.py --part P --out rows.tsv unit.c` puis
  `tools/ghidra_scripts/MarkExport.java rows.tsv tools/progress/ghidra_funcs_P.tsv` (run_ghidra_script,
  chemin complet), `save_program`.
- Renommer dans Ghidra (`RenameTsv.java`) toute fonction `FUN_` dont le rôle est compris, et dans les
  sources.
- En fin de lot : `tools/progress/gen_status.py`, `docs/method/partial_matches.md` (retirer les réglées,
  noter les astuces), `docs/method/session_handoff.md`, mémoire projet.

## Contraintes

- Commandes shell préfixées par `rtk` ; vérifications longues au premier plan, une à la fois.
- Ne pas exporter/copier la source `ntr_bootrom`.
- `check.py` est le juge : aucune autre fonction d'une unité ne doit régresser (comparer le nombre de
  `OK` avant/après).
