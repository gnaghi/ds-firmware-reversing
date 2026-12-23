/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_text.c

  Texts of the ARM9 boot: the four fonts, the message files of the six
  languages (blocks INF1: offsets, DAT1: UTF-8 strings), message decoding
  to UTF-16.

  Original functions: 0x02324CEC .. 0x02324E43 (Thumb); 0x02324C70 is in boot_font_init.c.
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_text.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

#define FW_MSG_BLOCK_INF1   0x31464E49  /* "INF1" */
#define FW_MSG_BLOCK_DAT1   0x31544144  /* "DAT1" */

/* message file: 32-byte header, then blocks */
typedef struct FWMsgFile
{
    u8      pad0[12];
    int     blockCount;                 /* +0x0C */
    u8      pad10[16];
}
FWMsgFile;

typedef struct FWMsgBlock
{
    u32     kind;                       /* +0x00 */
    u32     size;                       /* +0x04 */
}
FWMsgBlock;

/* message table of a language */
typedef struct FWMsgTable
{
    u32    *offset;                     /* INF1 + 16: offsets of the messages in data */
    u8     *data;                       /* DAT1 + 8: UTF-8 strings */
}
FWMsgTable;

extern const u16 fwTextIndex[];         /* 0x023304A8: text id -> message */
extern FWMsgFile gui_msg_jp;            /* 0x023D6860 */
extern FWMsgFile gui_msg_en;            /* 0x023D8200 */
extern FWMsgFile gui_msg_fr;            /* 0x023D9640 */
extern FWMsgFile gui_msg_de;            /* 0x023DAC80 */
extern FWMsgFile gui_msg_it;            /* 0x023DC280 */
extern FWMsgFile gui_msg_es;            /* 0x023DD860 */

u16            *msg_decode(u32 id, int language);
u16             text_get_item_index(int textId);
u16            *msg_get(int textId);
void            msg_set_language(int language);
void            msg_init(void);
void            msg_parse_file(FWMsgFile *file, FWMsgTable *table);

FWFont          fwFont[4];              /* 0x023543DC */
static int      sLanguage;              /* 0x0235445C */
static FWMsgTable sMsgTable[6];         /* 0x02354460 */
static u16      sMsgBuf[512];           /* 0x02354490 */

/*---------------------------------------------------------------------------*
  Name:         msg_decode

  Description:  decodes message id of a language (UTF-8, up to 3 bytes)
                into the message buffer.

  Original:     0x02324CEC
 *---------------------------------------------------------------------------*/
u16 *msg_decode(u32 id, int language)
{
    const u8 *src = sMsgTable[language].data + sMsgTable[language].offset[id & 0xFFFF];
    u16    *dst = sMsgBuf;

    while (*src)
    {
        if (*src < 0x80)
        {
            *dst = *src;
            src += 1;
        }
        else if (*src >= 0xE0)
        {
            *dst = (u16)((((src[0] & 0xF) << 4 | (src[1] >> 2 & 0xF)) << 8) | ((src[1] & 3) << 6 | (src[2] & 0x3F)));
            src += 3;
        }
        else if ((*src & 0xE0) == 0xC0)
        {
            *dst = (u16)((u16)((src[0] & 0x1C) >> 2) << 8 | ((u16)((src[0] & 3) << 6) | (u16)(src[1] & 0x3F)));
            src += 2;
        }
        dst++;
    }
    *dst = 0;
    return sMsgBuf;
}

/*---------------------------------------------------------------------------*
  Name:         text_get_item_index

  Description:  text table item of a text id.

  Original:     0x02324D90
 *---------------------------------------------------------------------------*/
u16 text_get_item_index(int textId)
{
    return fwTextIndex[textId];
}

/*---------------------------------------------------------------------------*
  Name:         msg_get

  Description:  message textId in the current language.

  Original:     0x02324D9C
 *---------------------------------------------------------------------------*/
u16 *msg_get(int textId)
{
    return msg_decode((u32)textId, sLanguage);
}

/*---------------------------------------------------------------------------*
  Name:         msg_set_language

  Description:  sets the language of the messages.

  Original:     0x02324DAC
 *---------------------------------------------------------------------------*/
void msg_set_language(int language)
{
    sLanguage = language;
}

/*---------------------------------------------------------------------------*
  Name:         msg_init

  Description:  sets up the message tables of the six languages.

  Original:     0x02324DB8
 *---------------------------------------------------------------------------*/
void msg_init(void)
{
    FWMsgFile *files[6] = { &gui_msg_jp, &gui_msg_en, &gui_msg_fr,
                            &gui_msg_de, &gui_msg_it, &gui_msg_es };
    int     i;

    for (i = 0; i < 6; i++)
    {
        msg_parse_file(files[i], &sMsgTable[i]);
    }
    sLanguage = FW_CONFIG_OPTION.language;
}

/*---------------------------------------------------------------------------*
  Name:         msg_parse_file

  Description:  finds the INF1 and DAT1 blocks of a message file.

  Original:     0x02324E08
 *---------------------------------------------------------------------------*/
void msg_parse_file(FWMsgFile *file, FWMsgTable *table)
{
    int     i;
    int     blockCount = file->blockCount;
    FWMsgBlock *block = (FWMsgBlock *)(file + 1);

    table->offset = NULL;
    table->data = NULL;
    for (i = 0; i < blockCount; i++)
    {
        switch (block->kind)
        {
        case FW_MSG_BLOCK_INF1:
            table->offset = (u32 *)((u8 *)block + 16);
            break;
        case FW_MSG_BLOCK_DAT1:
            table->data = (u8 *)block + 8;
            break;
        }
        block = (FWMsgBlock *)((u8 *)block + block->size);
    }
}
