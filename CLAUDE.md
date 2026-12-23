# CLAUDE.md — reversing du firmware DS (dépôt privé)

Reconstruction en C du firmware DS Lite (2006-03-08) qui, compilée avec la **chaîne d'origine**
(CodeWarrior `mwccarm` 1.2/base, libs Thumb, FINALROM, voir `docs/method/toolchain_identification.md`),
reproduit le binaire **octet à octet**. Échanges avec l'utilisateur en français, artefacts en anglais.

**Dépôt privé** : `src/match` contient des sources Nintendo. Ne jamais le publier ni en copier du code
dans Kameware. Le firmware libre s'écrit dans le dépôt `kameware` depuis `kameware/docs/spec/`
uniquement ; ce dépôt-ci sert à compléter la spec quand elle ne suffit pas.

**Aucun binaire de firmware, de BIOS ou de jeu dans git**, même découpé (`src/match/arm9gui/data/*.bin`
est régénéré par `tools/match/extract_gui_data.py`). Les tables Blowfish de
`tools/fw_extract/src/blowfish.c` sont gardées volontairement.

## État

Phase de matching close le 2026-10-04 : 98,1 % des octets de code identiques (2548/2559 fonctions ;
ARM7 boot et GUI 100 %, ARM9 boot 99,0 %, ARM9 GUI 96,0 %), 11 partiels acceptés
(`docs/method/partial_matches.md`). Reste ouvert : le relink ARM7 (`docs/method/link/arm7_link_plan.md`).

- Reprise de session : `docs/method/session_handoff.md`.
- Suivi : `docs/progress.md`, généré par `tools/progress/gen_status.py` depuis les exports Ghidra
  `tools/progress/ghidra_funcs_*.tsv`.
- Fonctions SDK déjà identifiées : `tools/sdk_match/matches.txt`, ne pas les décompiler.
- Bases Ghidra : `arm9boot` 0x02320000, `arm7boot_rebased` 0x037FA800, `arm9gui` 0x02358B20,
  `arm7gui` 0x02300200.
- Chemins locaux (dumps, SDK, devkitARM) : variables de `config.example`.
- Les chemins `kameware/docs/...` désignent l'autre dépôt ; les mentions de `fw/` dans les anciens
  documents aussi (`fw/x` est devenu `kameware/src/x`).

## Lisibilité du code reconstruit (règle permanente, demandée 2026-10-03)

- **La maintenabilité et la lisibilité sont les points clés.** Le code de `src/match/` doit se lire comme du code écrit par un humain, pas comme une décompilation.
- **Variables locales, paramètres, champs de structures et statiques : noms significatifs** qui disent ce que la valeur représente (`roomIndex`, `penSpeed`, `firstVisibleRow`, `memberCount`…), jamais `i2`, `tmp`, `v`, `p`, `a`, `r`, `x0` quand un nom parlant existe. Compteurs de boucle courts (`i`, `j`) seulement pour un simple parcours d'index.
- Constantes magiques → `#define`/enum nommés ; types → structures nommées avec champs commentés.
- Les noms de **fonctions** imposés par l'export Ghidra (`FUN_xxx`, noms historiques trompeurs) restent tant que `check.py` les exige ; les renommer dans Ghidra (et la source) dès que leur rôle est compris.
- Le nommage n'altère pas le code généré : il se fait sans casser le matching (vérifier avec `check.py` après chaque passe).
- **Passe de lisibilité faite** (2026-10-03/04 sur toutes les unités, 2026-10-10 pour les noms trompeurs relevés par la spec) : outils `tools/match/rename_funcs.py` (sources + TSV + lignes Ghidra), `rename_data.py`, `rename_locals.py`, preuve par `tools/match/objsnap.py cmp` (aucun octet généré ne change). Tout nouveau renommage suit la même méthode.

## Architecture du firmware (rappel essentiel)

Firmware = 256 Ko (`0x40000`) en flash SPI. 5 parts + header + données WiFi + settings utilisateur (2 copies).

| Part | Contenu | Compression | Chiffrement | Processeur |
|------|---------|-------------|-------------|------------|
| 1 | ARM9 boot | LZ77 | Blowfish | ARM9 (ARMv5TE) |
| 2 | ARM7 boot | LZ77 | Blowfish | ARM7 (ARMv4T) |
| 3 | ARM9 GUI (menu) | Huffman | — | ARM9 |
| 4 | ARM7 WiFi/GUI | Huffman | — | ARM7 |
| 5 | Données/graphismes GUI | Huffman | — | ARM9 |

Parts 1/2 : déchiffrées et décompressées par le BIOS ; parts 3 à 5 : chargées par le boot du firmware.
Formats détaillés : `kameware/docs/spec/02_flash_image.md`.
