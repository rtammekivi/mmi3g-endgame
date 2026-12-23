/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 __sdivsi3_i4=0x08048e3c */
#include "../mmi/mmiLibrary.h"

enum { ERROR_NO_TEXT = -101, ERROR_EMPTY = -102, NOTE_POINT = 2, NOTE_SIZE = 64, MAX_TEXT = 32, SCALE = 254 };

struct SNavNoteData {
    short m_kind;
    short m_unknown2;
    SKdvPoint m_point;
    char m_unknown16[28];
    unsigned m_number;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
};

extern const char s_noteFile[] __asm__("s_098a3c7c");
extern const char s_tooBig[] __asm__("s_098a3ce8");
extern const char s_xTooSmall[] __asm__("s_098a3d10");
extern const char s_xTooBig[] __asm__("s_098a3d40");
extern const char s_yTooSmall[] __asm__("s_098a3d70");
extern const char s_yTooBig[] __asm__("s_098a3da0");

void setPoint(SKdvPoint *point, int x, int y) __asm__("FUN_0827c3b8");
int widthBetween(const SKdvPoint *from, const SKdvPoint *to) __asm__("FUN_0827c670");
int heightBetween(const SKdvPoint *from, const SKdvPoint *to) __asm__("FUN_0827c450");
int encodeNote(const SNavNoteData *note, char *text, int size) __asm__("FUN_08eddc3c");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

int encodeNote(const SNavNoteData *note, char *text, int size)
{
    int numberStart;
    int areaStart;
    int end;
    unsigned short height = 0;
    unsigned short width = 0;
    unsigned char yOffset = 0;
    unsigned char xOffset = 0;
    if (!text) {
        mmiTrace(&traceMmiParameter, s_noteFile, 199, ERROR_NO_TEXT);
        return ERROR_NO_TEXT;
    }
    if (size <= 1) {
        mmiTrace(&traceMmiParameter, s_noteFile, 200, ERROR_EMPTY);
        return ERROR_EMPTY;
    }
    if (size > NOTE_SIZE)
        size = NOTE_SIZE;
    size--;
    if (size > MAX_TEXT)
        size = MAX_TEXT;
    numberStart = size;
    areaStart = size;
    end = size;
    if (note->m_kind == NOTE_POINT) {
        int left = size - 16;
        if (areBoth(note->m_number != 0, left > 3)) {
            numberStart = size - 3;
            end = size - 4;
            left -= 4;
            areaStart = size - 3;
        }
        SKdvPoint point;
        SKdvPoint first;
        SKdvPoint last;
        setPoint(&point, note->m_point.m_x, note->m_point.m_y);
        setPoint(&first, note->m_left, note->m_bottom);
        setPoint(&last, note->m_right, note->m_top);
        if ((first.m_x || first.m_y || last.m_x || last.m_y) && left > 5) {
            int areaHeight = heightBetween(&last, &first);
            int areaWidth = widthBetween(&last, &first);
            int x = 0;
            if (areaWidth)
                x = (widthBetween(&point, &first) * SCALE + areaWidth / 2) / areaWidth;
            int y = 0;
            if (areaHeight)
                y = (heightBetween(&point, &first) * SCALE + areaHeight / 2) / areaHeight;
            areaHeight += 5;
            areaHeight /= 10;
            areaWidth += 5;
            areaWidth /= 10;
            if (isEither(areaHeight > 0xffff, areaWidth > 0xffff)) {
                mmiTrace(&traceMmiParameter, s_tooBig, areaWidth, areaHeight);
            } else {
                height = areaHeight;
                width = areaWidth;
                if (x < 0) {
                    mmiTrace(&traceMmiWarning, s_xTooSmall, x);
                    x = 0;
                }
                if (x > SCALE) {
                    mmiTrace(&traceMmiWarning, s_xTooBig, x);
                    x = SCALE;
                }
                if (y < 0) {
                    mmiTrace(&traceMmiWarning, s_yTooSmall, y);
                    y = 0;
                }
                if (y > SCALE) {
                    mmiTrace(&traceMmiWarning, s_yTooBig, y);
                    y = SCALE;
                }
                xOffset = x + 1;
                yOffset = y + 1;
                areaStart -= 6;
                end = areaStart - 1;
            }
        }
    }
    text[0] = -1;
    int i;
    for (i = 1; i < size; i++) {
        if (i < end) {
            text[i] = ((const char *)note)[i - 1] ^ text[0];
        } else if (i == end) {
            text[i] = text[0];
        } else if (i < numberStart) {
            switch (i - areaStart) {
            case 0:
                text[i] = yOffset ^ text[0];
                break;
            case 1:
                text[i] = xOffset ^ text[0];
                break;
            case 2:
                text[i] = height >> 8 ^ text[0];
                break;
            case 3:
                text[i] = height ^ text[0];
                break;
            case 4:
                text[i] = width >> 8 ^ text[0];
                break;
            case 5:
                text[i] = width ^ text[0];
                break;
            }
        } else {
            text[i] = note->m_number >> ((numberStart - i + 2) << 3) ^ text[0];
        }
        if (!text[i]) {
            text[0]--;
            if (!text[0]) {
                mmiTrace(&traceMmiParameter, s_noteFile, 328, 0);
                return -1;
            }
            i = 0;
        }
    }
    text[i++] = 0;
    return i;
}
