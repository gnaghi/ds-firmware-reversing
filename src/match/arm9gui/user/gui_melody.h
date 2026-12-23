/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_melody.h

  Melody format shared by gui_melody.c and gui_melody_rest.c.
 *---------------------------------------------------------------------------*/
#ifndef GUI_MELODY_H_
#define GUI_MELODY_H_

#include "gui9.h"

#define MELODY_NOTES        17
#define MELODY_NOTE_MAX     24          /* higher values are commands */
#define MELODY_CUT          25
#define MELODY_STOP_NOTE    26
#define MELODY_END          27

/* melody (26 bytes) */
typedef struct Melody
{
    u8          type;                   /* +0x00: 1 default melody */
    u8          length;                 /* +0x01: frames per note, 1-48 */
    u8          pad2[2];
    u8          flags;                  /* +0x04: 1 random detune, 2 swing, 4 modulation */
    u8          pad5;
    u8          note[MELODY_NOTES + 3]; /* +0x06 */
}
Melody;

void            melody_make_rests(Melody *melody, int count);

#endif /* GUI_MELODY_H_ */
