#ifndef SNAPSHOT_H
#define SNAPSHOT_H

#include "layermanager.h"

int saveSurface(const char *filename, gf_surface_t surface) __asm__("FUN_0804f794");
void saveDisplay(Display *display, const char *filename, gf_dev_t device, Chip chip) __asm__("FUN_0804f834");
void saveDisplayable(Displayable *displayable, const char *filename, gf_dev_t device, Chip chip)
    __asm__("FUN_08050098");
void saveDisplayableAlpha(Displayable *displayable, const char *filename) __asm__("FUN_0805022c");

#endif
