# Session prompt — readability pass (renaming) of the phase-1 sources

Copy the block below as the first message of a new Claude Code session opened in
`D:\projets\programmation\DS\firmware\nioufw`.

---

Projet nioufw (firmware DS). Lis d'abord `CLAUDE.md`, `docs/method/session_handoff.md` et la mémoire projet.
La phase 1 (matching decomp) est quasi terminée : ARM7 boot et ARM7 GUI à 100 %, ARM9 GUI 94,2 %,
ARM9 boot 91,7 % (voir `docs/progress.md`). Ta tâche : **la passe de lisibilité prévue par la règle
« Lisibilité du code reconstruit » de `CLAUDE.md`**, sans casser le matching. Travaille en autonomie,
unité par unité, sans me demander de validation ; fais un point d'étape en français à la fin de chaque
lot. Code, commentaires, docs et commentaires Ghidra en anglais.

## Périmètre et ordre

1. `src/match/arm9gui/user/*.c` (+ `gui9.h`, `gui_chat.h`, `gui_kbd.h`, `gui_wm.h`) — les unités les
   plus anciennes d'abord (gui_main, gui_menu, gui_agblcd, gui_language, gui_theme, gui_calib,
   gui_nickname, gui_textbuf, gui_message, gui_alarm, gui_time, gui_date, gui_birthday, gui_autoboot,
   gui_splash, gui_dslite, gui_melody, gui_keyboard, gui_app_fade, gui_repeat, gui_chat_*), les plus
   récentes (gui_dlplay, gui_wm, gui_rtc, gui_acsign*) sont déjà en grande partie nommées.
2. `src/match/arm9boot/user/*.c`.
3. `src/match/arm7boot/user/`, `src/match/arm7gui/user/`.
4. Ne PAS toucher aux copies de sources SDK (`src/match/*/sdk/**`, y compris `libwm_old/`,
   `libmb_old/`) : elles doivent rester identiques au SDK, à l'exception des patchs `NIOUFW_*` déjà
   présents.

## Ce qu'il faut renommer

- Variables locales, paramètres, champs de structures, statiques/globales : noms qui disent ce que la
  valeur représente (`roomIndex`, `penSpeed`, `firstVisibleRow`…). Pas de `i2`, `tmp`, `v`, `p`, `x0`
  quand un nom parlant existe ; `i`/`j` seulement pour un simple parcours d'index.
- Constantes magiques → `#define` / `enum` nommés (préférer les noms du SDK quand ils existent :
  `REG_*`, `GX_*`, `PAD_*`, `WM_*`…). Champs `rsvXX`/`unkXX` → nom réel dès que le rôle est compris.
- Fonctions `FUN_xxxxxxxx` et noms historiques trompeurs (`spi_*`, `mem_*`, `anim_*`, `kbd_helper`,
  `vector_*`, `decomp_*`…) : choisir un nom selon le rôle, le renommer **dans Ghidra** (programme de la
  part, `tools/ghidra_scripts/RenameTsv.java` : TSV `addr<TAB>ancien<TAB>nouveau`, lancé par
  `run_ghidra_script` avec le chemin complet), puis réexporter le TSV
  (`tools/ghidra_scripts/MarkExport.java` avec `-` comme fichier de lignes) et enfin renommer dans
  toutes les sources (`grep -rn` sur `src/match/`). `check.py` mappe les noms via
  `tools/progress/ghidra_funcs_<part>.tsv` : source et Ghidra doivent porter le même nom.
- Ajouter/compléter l'en-tête de chaque fonction (`Name`, `Description`, `Original: 0x…`) et le
  commentaire de chaque champ de structure.

## Règles de sûreté (matching)

- Le renommage ne doit changer aucun octet. Après chaque fichier :
  `python tools/match/check.py --part <part> <unit.c>` → même nombre de `OK` qu'avant (noter le compte
  avant de commencer : `grep -c "^OK"`).
- **Attention : chez mwccarm l'ordre des DÉCLARATIONS des variables locales fixe l'allocation des
  registres et des emplacements de pile.** Ne jamais réordonner, fusionner, scinder ou déplacer des
  déclarations ; ne pas transformer une expression en variable nommée (ni l'inverse) ; ne pas changer
  un `int` en `u16`, un index en pointeur, un `if` en ternaire, l'ordre des opérandes, ni l'ordre des
  `case`. Renommer uniquement, à l'identique sinon.
- Les fonctions marquées PARTIAL (liste dans `docs/method/partial_matches.md`) peuvent être renommées aussi,
  mais leur nombre d'octets de différence ne doit pas augmenter.
- Les noms imposés par l'interface externe (callbacks passés au SDK, symboles appelés depuis une autre
  part) se renomment partout à la fois (sources des deux parts + les deux programmes Ghidra si besoin).

## Outils

- `tools/match/check.py --asm` (diff), `tools/match/asmdiff.py --part P unit.c FUNC [--regs]` (diff
  d'instructions nettoyé), `tools/match/fwpool.py` (valeurs des `DAT_`), `tools/progress/gen_status.py`
  (à relancer à la fin de chaque lot), Ghidra MCP (`decompile_function`, `get_function_callers`, …).
- Commandes shell préfixées par `rtk`. Pas d'export de la source `ntr_bootrom`.
- Lancer les vérifications longues au premier plan, une à la fois (les commandes en arrière-plan sont
  tuées quand la mémoire manque).

## Fin de chaque lot

- Ghidra : noms + commentaires de fonctions à jour, programme enregistré (`save_program`).
- `gen_status.py`, puis mise à jour de `docs/method/session_handoff.md` (ce qui a été renommé, où reprendre)
  et de la mémoire projet si une règle nouvelle apparaît.
- Point d'étape : unités traitées, fonctions renommées dans Ghidra, nombre de `OK` inchangé.
