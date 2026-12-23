/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_label.h

  Labels (boot_label.c, boot_label_text.c).
 *---------------------------------------------------------------------------*/

#ifndef NIOUFW_BOOT_LABEL_H_
#define NIOUFW_BOOT_LABEL_H_

#include "boot_obj.h"

/* Not in fw_boot_api.h: the GUI declares these with an int index (see gui9.h); the boot units
   use the real u16 parameter. */
void            label_set_item(FWLabel *label, void *textTable, u16 itemIndex);
void            label_add_item(FWLabelList *list, FWLabel *label, void *textTable, u16 itemIndex);



#endif
