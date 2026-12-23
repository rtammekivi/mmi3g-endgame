#ifndef NAVNOTE_H
#define NAVNOTE_H

#include "../kdv/kdvData.h"

enum { NOTE_POINT = 2, NOTE_LINE = 3 };

struct SNotePoint {
    int m_x;
    int m_y;
};

struct SNavNote {
    short m_kind;
    short m_number;
    int m_x;
    int m_y;
    char m_text[32];
    int m_values[5];
};

const SNavNote *readNotePoint(const SNavNote *note, SKdvPoint *point) __asm__("FUN_08eddb94");
const SNavNote *readNoteBox(const SNavNote *note, SKdvPoint *from, SKdvPoint *to) __asm__("FUN_08eddbe8");
int writeNote(const SNavNote *note, char *text, int size) __asm__("FUN_08eddc3c");

#endif
