/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_names.c

  PictoChat log: cache of the sender name labels (10 entries reused from
  frame to frame).

  Original functions: 0x023652EC .. 0x02365443 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_names.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define NAME_ENTRIES        10
#define NAME_CHARS          10

/* 72 bytes */
typedef struct NameEntry
{
    u16         name[NAME_CHARS + 1];   /* +0x00 */
    u16         pad16;
    FWLabel     label;                  /* +0x18 */
    u8          used;                   /* +0x44 */
    u8          shown;                  /* +0x45: drawn this frame */
    u16         pad46;
}
NameEntry;

extern u16      wcsncmp(const u16 *a, const u16 *b, int n);

/* GUI data (Part 5) */
extern FWTextTable gui_chat_log_texts;  /* 0x023A5FF4: text items */

NameEntry      *name_cache_free_entry(NameEntry *table);
NameEntry      *name_cache_find(NameEntry *table, const u16 *name);
void            name_cache_release_unused(void);
FWLabel        *name_cache_get_label(const u16 *name);
void            name_cache_begin_frame(void);
void            name_cache_init(void);

static NameEntry sNames[NAME_ENTRIES];  /* 0x0237F888 */

/*---------------------------------------------------------------------------*
  Name:         name_cache_free_entry

  Description:  free entry (the first one if none).

  Original:     0x023652EC
 *---------------------------------------------------------------------------*/
NameEntry *name_cache_free_entry(NameEntry *table)
{
    int     i;

    for (i = 0; i < NAME_ENTRIES; i++)
    {
        NameEntry *entry = &table[i];

        if (!entry->used)
        {
            return entry;
        }
    }
    return table;
}

/*---------------------------------------------------------------------------*
  Name:         name_cache_find

  Description:  entry of a name (new label if not cached).

  Original:     0x02365314
 *---------------------------------------------------------------------------*/
NameEntry *name_cache_find(NameEntry *table, const u16 *name)
{
    int     i;
    NameEntry *entry;

    for (i = 0; i < NAME_ENTRIES; i++)
    {
        if (wcsncmp(table[i].name, name, NAME_CHARS) == 0)
        {
            return &table[i];
        }
    }
    entry = name_cache_free_entry(table);
    MI_CpuCopyFast(name, entry->name, 22);
    label_set_string(&entry->label, entry->name);
    entry->used = 1;
    return entry;
}

/*---------------------------------------------------------------------------*
  Name:         name_cache_release_unused

  Description:  frees the entries not drawn this frame.

  Original:     0x0236536C
 *---------------------------------------------------------------------------*/
void name_cache_release_unused(void)
{
    int     i;

    for (i = 0; i < NAME_ENTRIES; i++)
    {
        NameEntry *entry = &sNames[i];

        if (entry->used && !entry->shown)
        {
            MI_CpuClearFast(entry, 22);
            entry->used = 0;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         name_cache_get_label

  Description:  label of a name, marked drawn.

  Original:     0x023653B8
 *---------------------------------------------------------------------------*/
FWLabel *name_cache_get_label(const u16 *name)
{
    NameEntry *entry = name_cache_find(sNames, name);

    entry->shown = 1;
    return &entry->label;
}

/*---------------------------------------------------------------------------*
  Name:         name_cache_begin_frame, name_cache_init

  Description:  start of frame; creation.

  Original:     0x023653D8, 0x023653FC
 *---------------------------------------------------------------------------*/
void name_cache_begin_frame(void)
{
    int     i;

    for (i = 0; i < NAME_ENTRIES; i++)
    {
        sNames[i].shown = 0;
    }
}

void name_cache_init(void)
{
    int     i;

    MI_CpuClearFast(sNames, sizeof(sNames));
    for (i = 0; i < NAME_ENTRIES; i++)
    {
        label_add_item(label_get_main_list(), &sNames[i].label, &gui_chat_log_texts, 1);
    }
}
