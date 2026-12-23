/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_melody.c

  Melodies of up to 17 notes played on 4 NitroSystem sound handles (one
  per player): a note is the pitch (semitones) of a fixed sequence of the
  sound archive; also the wrappers of the GUI expanded heap.

  Original functions: 0x02360B94 .. 0x02360F17 (Thumb), except 0x02360E34 (gui_melody_rest.c).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_melody.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"
#include "gui_melody.h"

typedef struct MelodyVoice
{
    FWSndHandle handle;                 /* +0x00 */
    Melody      melody;                 /* +0x04 */
    u16         pad1E;
    u32         start;                  /* +0x20: frame of the start */
    int         active;                 /* +0x24 */
    u16         wait;                   /* +0x28: frames before the next note */
    u16         length;                 /* +0x2A */
    u8          index;                  /* +0x2C: next note */
    u8          detune;                 /* +0x2D */
    u8          pad2E[2];
}
MelodyVoice;

extern void     NNS_SndHandleInit(FWSndHandle *handle);
extern void     NNS_SndPlayerStopSeq(FWSndHandle *handle, int fadeFrame);
extern void     NNS_SndPlayerSetTrackPitch(FWSndHandle *handle, u16 trackBitMask, int pitch);
extern void     NNS_SndPlayerSetTrackModDepth(FWSndHandle *handle, u16 trackBitMask, int depth);
extern BOOL     NNS_SndArcPlayerStartSeqArcEx(FWSndHandle *handle, int playerNo, int bankNo, int playerPrio,
                                              int seqArcNo, int index);
extern void    *NNS_FndCreateExpHeapEx(void *startAddress, u32 size, u16 optFlag);
extern void    *NNS_FndAllocFromExpHeapEx(void *heap, u32 size, int alignment);
extern void     NNS_FndFreeToExpHeap(void *heap, void *memBlock);

extern const Melody gui_melody_default; /* 0x02373638 */

void            melody_set_note_length(int voiceIndex);
void            melody_update(void);
void            melody_start_requested(void);
int             melody_note_count(const Melody *melody);
void            melody_request(const Melody *melody);
void            melody_init(void);
void            gui_heap_free(void *block);
void           *gui_heap_alloc_aligned(u32 size, int alignment);
void           *gui_heap_alloc(u32 size);
void            gui_heap_init(void);

static const Melody *sNext;             /* 0x02375D9C: melody to start */
static u32      sFrame;                 /* 0x02375DA0 */
static MelodyVoice sVoice[4];           /* 0x02375DA4 */
static void    *sHeap;                  /* 0x02375E64 */

/*---------------------------------------------------------------------------*
  Name:         melody_set_note_length

  Description:  length of the current note (swing: long / short).

  Original:     0x02360B94
 *---------------------------------------------------------------------------*/
void melody_set_note_length(int voiceIndex)
{
    MelodyVoice *voice = &sVoice[voiceIndex];
    u16     length = voice->length;

    if (voice->melody.flags & 2)
    {
        if (voice->index % 2)
        {
            voice->wait = (u16)(length + length / 3);
        }
        else
        {
            voice->wait = (u16)(length - length / 3);
        }
    }
    else
    {
        voice->wait = length;
    }
}

/*---------------------------------------------------------------------------*
  Name:         melody_update

  Description:  per frame: next note of each voice.

  Original:     0x02360BE4
 *---------------------------------------------------------------------------*/
void melody_update(void)
{
    s8      note;
    u8      i;

    for (i = 0; i < 4; i++)
    {
        MelodyVoice *voice = &sVoice[i];
        Melody *melody = &voice->melody;

        if (voice->active)
        {
            if (voice->wait == 0)
            {
                if (voice->index == 0)
                {
                    voice->length = melody->length;
                }
                if (voice->index >= MELODY_NOTES)
                {
                    note = MELODY_END;
                }
                else
                {
                    note = voice->melody.note[voice->index++];
                }
                if (note <= MELODY_NOTE_MAX)
                {
                    melody_set_note_length(i);
                    NNS_SndPlayerStopSeq(&voice->handle, 0);
                    (void)NNS_SndArcPlayerStartSeqArcEx(&voice->handle, i, 0, 96, 0, 0);
                    if (melody->flags & 1)
                    {
                        s8      delta = (s8)((sFrame % voice->detune & 3) - 2);

                        voice->detune++;
                        note = (s8)(note + delta);
                        if (note < 0)
                        {
                            note = 0;
                        }
                        else if (note > MELODY_NOTE_MAX)
                        {
                            note = MELODY_NOTE_MAX;
                        }
                    }
                    NNS_SndPlayerSetTrackPitch(&voice->handle, 1, note << 6);
                    if (melody->flags & 4)
                    {
                        NNS_SndPlayerSetTrackModDepth(&voice->handle, 1, 40);
                    }
                }
                else if (note == MELODY_STOP_NOTE)
                {
                    melody_set_note_length(i);
                    NNS_SndPlayerStopSeq(&voice->handle, 0);
                }
                else if (note == MELODY_CUT)
                {
                    melody_set_note_length(i);
                }
                else if (note == MELODY_END)
                {
                    voice->active = 0;
                    NNS_SndPlayerStopSeq(&voice->handle, 0);
                }
            }
            else
            {
                voice->wait--;
            }
        }
    }
    sFrame++;
    snd_capture_watchdog();
}

/*---------------------------------------------------------------------------*
  Name:         melody_start_requested

  Description:  starts the requested melody on a free voice (or on the
                oldest one).

  Original:     0x02360D24
 *---------------------------------------------------------------------------*/
void melody_start_requested(void)
{
    u8      i;
    u8      oldest;
    u32     start;
    MelodyVoice *voice;

    if (sNext)
    {
        i = 0;
        oldest = 0;
        start = 0xFFFFFFFF;
        for (; i < 4; i++)
        {
            voice = &sVoice[i];
            if (voice->active == 0)
            {
                break;
            }
            if (start > voice->start)
            {
                start = voice->start;
                oldest = i;
            }
        }
        if (i == 4)
        {
            i = oldest;
        }
        voice = &sVoice[i];
        voice->active = 1;
        voice->wait = 0;
        voice->index = 0;
        voice->detune = (u8)((sFrame & 15) + 3);
        voice->start = sFrame;
        voice->melody = *sNext;
        sNext = NULL;
    }
}

/*---------------------------------------------------------------------------*
  Name:         melody_note_count

  Description:  checks a melody.

  Returns:      its number of notes, 0 if not valid

  Original:     0x02360DB8
 *---------------------------------------------------------------------------*/
int melody_note_count(const Melody *melody)
{
    u8      noteCount = 0;
    u8      i;

    if (melody->length == 0 || melody->length > 48)
    {
        return 0;
    }
    do
    {
        if (melody->note[noteCount++] == MELODY_END)
        {
            break;
        }
    }
    while (noteCount < MELODY_NOTES);
    for (i = 0; i < noteCount; i++)
    {
        if (melody->note[i] >= 29)
        {
            return 0;
        }
    }
    if (noteCount >= MELODY_NOTES)
    {
        noteCount = 0;
    }
    return noteCount;
}

/*---------------------------------------------------------------------------*
  Name:         melody_request

  Description:  requests a melody (the default one for type 1).

  Original:     0x02360E00
 *---------------------------------------------------------------------------*/
void melody_request(const Melody *melody)
{
    if (melody->type == 1)
    {
        sNext = &gui_melody_default;
    }
    else if (melody_note_count(melody))
    {
        sNext = melody;
    }
    else
    {
        sNext = NULL;
    }
}

/*---------------------------------------------------------------------------*
  Name:         melody_init

  Description:  initializes the voices.

  Original:     0x02360E64
 *---------------------------------------------------------------------------*/
void melody_init(void)
{
    u8      i;

    sNext = &gui_melody_default;
    for (i = 0; i < 4; i++)
    {
        MelodyVoice *voice = &sVoice[i];

        NNS_SndHandleInit(&voice->handle);
        voice->start = 0;
        melody_make_rests(&voice->melody, 16);
    }
}

/*---------------------------------------------------------------------------*
  Name:         gui_heap_free .. gui_heap_init

  Description:  expanded heap of the GUI (main memory 0x02004000-0x02180000).

  Original:     0x02360EAC, 0x02360EC0, 0x02360ED8, 0x02360EEC
 *---------------------------------------------------------------------------*/
void gui_heap_free(void *block)
{
    NNS_FndFreeToExpHeap(sHeap, block);
}

void *gui_heap_alloc_aligned(u32 size, int alignment)
{
    return NNS_FndAllocFromExpHeapEx(sHeap, size, alignment);
}

void *gui_heap_alloc(u32 size)
{
    return NNS_FndAllocFromExpHeapEx(sHeap, size, 4);
}

void gui_heap_init(void)
{
    if (sHeap == NULL)
    {
        sHeap = NNS_FndCreateExpHeapEx((void *)0x02004000, 0x17C000, 0);
    }
}
