# Files to provide

Git ignores everything here except this file. Use the dump of your own console.

| File | Used by |
|---|---|
| `firmware.bin` (any name), 256 KB flash dump | `tools/fw_extract`, `tools/fw_pack` |
| `dumped/arm9boot.bin` | part 1, base 0x02320000 |
| `dumped/arm7boot_rebased.bin` | part 2, base 0x037FA800 |
| `dumped/arm9gui.bin` | part 3, base 0x02358B20 |
| `dumped/arm7gui.bin` | part 4, base 0x02300200 |
| `dumped/gui_data.bin` | part 5, base 0x023A4760 |
| `variants/fw1` .. `variants/fw7` | the seven Nintendo versions, extracted (`tools/variants/`) |

`tools/fw_extract/fw_extract dump/firmware.bin dump/parts` writes the parts as `part1_arm9boot.bin`,
`part2_arm7boot.bin`, `part3_arm9gui.bin`, `part4_arm7wifi.bin` and `part5_guidata.bin`: copy them
under the names above. Then make the 135 pieces of part 5 again:
`python3 tools/match/extract_gui_data.py`.
