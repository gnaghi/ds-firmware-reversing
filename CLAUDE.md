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

## Reprise du projet (état au 2026-12-23)

**Deux dépôts**, séparés le 2026-12-23 depuis l'ancien dossier `nioufw`, clonés côte à côte :

```
git clone https://github.com/gnaghi/kameware
git clone https://github.com/gnaghi/ds-firmware-reversing
```

- `kameware` (ex-nioufw) : firmware libre, privé pour l'instant, public à terme. État technique et
  prochaines étapes : `kameware/CLAUDE.md`.
- `ds-firmware-reversing` : ce dépôt, privé définitivement.
- Sur le PC Linux, ils sont dans `~/projets/programmation/DS/firmware/nioufw/`. L'utilisateur veut
  qu'ils y restent : ce dossier est sauvegardé régulièrement (un retrait par GitHub est possible). Le
  reste du dossier est une archive. Éviter d'utiliser git sur deux machines synchronisées en même temps.
- Auteur des commits : `gnaghi`, adresse `noreply` de GitHub (config locale de chaque dépôt, à
  refaire après un clone).

**Prochaine étape** : faire tourner Kameware dans le melonDS modifié. Ses sources (branche
`nioufw-remote`) étaient dans `D:/projets/programmation/DS/melonDS` sur le PC Windows ; demander à
l'utilisateur où les récupérer. Rien n'a tourné depuis le renommage, donc pas d'installation sur console
avant la réussite des trois séries de tests `emu-*`.

**Installation sur console** (l'utilisateur passera par l'installateur `RECOVERY.NDS`) : la DS Lite
dont la sauvegarde s'appelle `473601A9` tourne sous nioufw, dont le nouvel installateur ne reconnaît pas
les signatures.
1. Mettre à l'abri `NIOUFW/BACKUP/473601A9.BIN` depuis sa carte SD : firmware Nintendo d'origine,
   aucune copie trouvée sur le PC Linux.
2. Le copier dans `KAMEWARE/BACKUP/` sur la carte, sinon nioufw serait sauvegardé comme firmware d'origine.
3. Lancer `RECOVERY.NDS` depuis le menu de la cartouche et ponter SL1 (le bloc de démarrage change).

**Dumps** : aucun ne manque. Les versions v1 à v7 sont dans `../dump/variants/fw1..fw7` du PC (v7 =
CRC 0x0F1F, version reversée ; les autres lui sont comparées, spec chapitre 12). Seuls l'iQue (CRC
0xF96D) et la DS coréenne manquent, hors périmètre. Un dump de DS « phat » resterait utile pour sa
calibration WiFi. Les dumps ne sont dans aucun dépôt : `dump/README.md`.

**Décisions de l'utilisateur** : reversing toujours privé ; tables Blowfish gardées dans les deux
dépôts ; aucun binaire de firmware ; renommage complet en Kameware (signatures `KAMx`, dossier SD
`KAMEWARE/`).

**À décider avant de publier `kameware`** : les mentions de sources Nintendo consultées (Marionea,
BIOS) dans la spec et `recovery.md`. L'historique git deviendra public aussi.

Mettre cette section à jour à chaque fin de session.

## État du reversing

Phase de matching close le 2026-10-04 : 98,1 % des octets de code identiques (2548/2559 fonctions ;
ARM7 boot et GUI 100 %, ARM9 boot 99,0 %, ARM9 GUI 96,0 %), 11 partiels acceptés
(`docs/method/partial_matches.md`). Reste ouvert : le relink ARM7 (`docs/method/link/arm7_link_plan.md`).

- Méthode et historique du matching : `docs/method/session_handoff.md` (écrit avant la séparation).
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
