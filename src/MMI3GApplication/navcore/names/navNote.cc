/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memset=0x0804b7cc */
#include "navNote.h"

extern const char s_noText[] __asm__("d_098a3c78");
extern const SKdvPoint noPoint __asm__("d_0943586c");

extern "C" void *memset(void *to, int value, unsigned size);

void setPoint(SKdvPoint *point, int x, int y) __asm__("FUN_0827c3b8");
SNavNote *fillNote(SNavNote *note, short number, const SNotePoint *point, const char *text, int first, int second,
    int third, int fourth, int fifth) __asm__("FUN_08eddabc");
SNavNote *initNote(SNavNote *note, short number, const SNotePoint *point, const char *text, int first, int second,
    int third, int fourth, int fifth) __asm__("FUN_08eddb34");
int copyLimited(char *to, int size, const char *from, int limit) __asm__("FUN_08277d50");

SNavNote *fillNote(SNavNote *note, short number, const SNotePoint *point, const char *text, int first, int second,
    int third, int fourth, int fifth)
{
    memset(note, 0, sizeof *note);
    note->m_kind = NOTE_POINT;
    note->m_number = number;
    note->m_x = point->m_x;
    note->m_y = point->m_y;
    copyLimited(note->m_text, sizeof note->m_text, text ? text : s_noText, sizeof note->m_text);
    note->m_values[0] = first;
    note->m_values[1] = second;
    note->m_values[2] = third;
    note->m_values[3] = fourth;
    note->m_values[4] = fifth;
    return note;
}

SNavNote *initNote(SNavNote *note, short number, const SNotePoint *point, const char *text, int first, int second,
    int third, int fourth, int fifth)
{
    memset(note, 0, sizeof *note);
    return fillNote(note, number, point, text, first, second, third, fourth, fifth);
}

const SNavNote *readNotePoint(const SNavNote *note, SKdvPoint *point)
{
    switch ((unsigned short)note->m_kind) {
    case NOTE_POINT:
        setPoint(point, note->m_x, note->m_y);
        break;
    case NOTE_LINE:
        setPoint(point, note->m_x, note->m_y);
        break;
    default:
        *point = noPoint;
        break;
    }
    return note;
}

const SNavNote *readNoteBox(const SNavNote *note, SKdvPoint *from, SKdvPoint *to)
{
    if (note->m_kind != NOTE_POINT) {
        *from = noPoint;
        *to = noPoint;
    } else {
        setPoint(from, note->m_values[1], note->m_values[2]);
        setPoint(to, note->m_values[3], note->m_values[4]);
    }
    return note;
}
