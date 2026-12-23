/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memset=0x0804b7cc */
#include "navNote.h"

struct STraceChannel;

enum { NO_DATA = -101, NO_KEY = -102, COLOR_SIZE = 3, BOX_SIZE = 6, UNITS = 10, STEPS = 254 };

extern STraceChannel traceMmiParameter __asm__("d_09d2aa88");
extern const char s_badArgument[] __asm__("s_098a3c7c");

extern "C" void *memset(void *to, int value, unsigned size);

void noteTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
void swapInt(int *value) __asm__("FUN_08eddffc");
void setPoint(SKdvPoint *point, int x, int y) __asm__("FUN_0827c3b8");
void movePoint(SKdvPoint *point, int x, int y) __asm__("FUN_0827c5a4");
int decodeNote(SNavNote *note, const unsigned char *data) __asm__("FUN_08ede024");

static inline unsigned short swapShort(unsigned short value)
{
    return value >> 8 | value << 8;
}

static inline int hasColorAndBox(const unsigned char *bytes, unsigned length)
{
    if (bytes[length - 10] || !bytes[length - 9] || !bytes[length - 8])
        return 0;
    if (!bytes[length - 7] && !bytes[length - 6] && !bytes[length - 5] && !bytes[length - 4])
        return 0;
    if (!bytes[length - 3] && !bytes[length - 2] && !bytes[length - 1])
        return 0;
    return 1;
}

int decodeNote(SNavNote *note, const unsigned char *data)
{
    int isSwapped = 0;
    if (!data) {
        noteTrace(&traceMmiParameter, s_badArgument, 350, NO_DATA);
        return NO_DATA;
    }
    memset(note, 0, sizeof *note);
    if (!*data) {
        noteTrace(&traceMmiParameter, s_badArgument, 354, NO_KEY);
        return NO_KEY;
    }
    unsigned char *bytes = (unsigned char *)note;
    unsigned length;
    for (length = 0; length < sizeof *note && data[length + 1]; length++)
        bytes[length] = data[length + 1] ^ *data;
    if ((unsigned short)note->m_kind > 255) {
        isSwapped = 1;
        note->m_kind = swapShort(note->m_kind);
        note->m_number = swapShort(note->m_number);
    }
    if (note->m_kind == NOTE_POINT) {
        unsigned color = length;
        unsigned box = length;
        if (hasColorAndBox(bytes, length)) {
            color -= COLOR_SIZE;
            box -= COLOR_SIZE + BOX_SIZE;
        } else {
            const unsigned char *end = bytes + length;
            if (!end[-7] && end[-6] && end[-5] && (end[-4] || end[-3] || end[-2] || end[-1]))
                box -= BOX_SIZE;
            else if (!end[-4] && (end[-3] || end[-2] || end[-1]))
                color -= COLOR_SIZE;
        }
        if (isSwapped) {
            swapInt(&note->m_x);
            swapInt(&note->m_y);
        }
        if (color < length)
            note->m_values[0] = bytes[color] << 16 | bytes[color + 1] << 8 | bytes[color + 2];
        if (box < length) {
            SKdvPoint from;
            SKdvPoint to;
            const unsigned char *values = bytes + box;
            int row = values[0];
            int column = values[1];
            int height = ((values[2] << 8) + values[3]) * UNITS;
            int width = ((values[4] << 8) + values[5]) * UNITS;
            setPoint(&from, note->m_x, note->m_y);
            movePoint(&from, -((width * (column - 1) + STEPS / 2) / STEPS), -((height * (row - 1) + STEPS / 2) / STEPS));
            to = from;
            movePoint(&to, width, height);
            note->m_values[1] = from.m_x;
            note->m_values[2] = from.m_y;
            note->m_values[3] = to.m_x;
            note->m_values[4] = to.m_y;
        }
    }
    return length;
}
