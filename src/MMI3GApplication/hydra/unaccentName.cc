/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CGdbNameLanguage.h"
#include "CGnTrace.h"

extern const CGnTraceContext unaccentTrace __asm__("d_099f4bac");
extern const char s_099f4b3c[] __asm__("s_099f4b3c");
extern const char s_099f4b40[] __asm__("s_099f4b40");

struct SReplacement {
    const char *m_from;
    const char *m_to;
    unsigned m_isFirst : 1;
    unsigned m_isLast : 1;
    unsigned m_isMiddle : 1;
};

enum { LatinLast = 544, GreekFirst = 0x380, GreekLast = 127, CyrillicFirst = 0x400, CyrillicLast = 254 };
enum { PairAmount = 24, TripleAmount = 11 };

extern const unsigned short latinLetters[] __asm__("d_09a5da00");
extern const unsigned short greekLetters[] __asm__("d_09a5de40");
extern const unsigned short cyrillicLetters[] __asm__("d_09a5df40");
extern SReplacement pairs[PairAmount] __asm__("d_09a5e140");
extern SReplacement triples[TripleAmount] __asm__("d_09a5e260");

static inline int isEnabled(int flag) { return flag; }
static inline int isOneOf(char character, char first, char second)
{
    return (character == first) | (character == second);
}

void unaccentName(char *name, int isUnicode)
{
    GN_LIGHT_ASSERT(name, &unaccentTrace, GnError, 1350, s_099f4b3c, (s_099f4b40));
    if (!name)
        return;
    int count = 0;
    char *text = name;
    unsigned short character;
    do {
        unsigned short letter = 0;
        int size = 1;
        character = (unsigned char)*text;
        if (isUnicode) {
            if ((character & 0xe0) == 0xc0) {
                unsigned char next = text[1];
                if ((next & 0xc0) == 0x80) {
                    character = (character & 0x3f) << 6 | (next & 0x3f);
                    if (character <= LatinLast)
                        letter = latinLetters[character];
                    else if ((unsigned short)(character - GreekFirst) <= GreekLast)
                        letter = greekLetters[character - GreekFirst];
                    else if ((unsigned short)(character - CyrillicFirst) <= CyrillicLast)
                        letter = cyrillicLetters[character - CyrillicFirst];
                    size = 2;
                }
            } else {
                letter = (unsigned char)latinLetters[character];
            }
        } else {
            letter = (unsigned char)latinLetters[character];
        }
        if (!letter) {
            if (count > 3 && text[1 - count] == '\'' && isOneOf(text[-count], 'L', 'D')) {
                text[-count] += 'a' - 'A';
                if ((unsigned char)(text[2 - count] - 'a') <= 'z' - 'a')
                    text[2 - count] -= 'a' - 'A';
            } else if (count == 2) {
                for (unsigned i = 0; i < PairAmount; i++) {
                    if (text[-2] == pairs[i].m_from[0] && text[-1] == pairs[i].m_from[1]) {
                        int isFirst = text - name == 2;
                        int isLast = character == 0;
                        if ((isFirst && pairs[i].m_isFirst) || (isLast && pairs[i].m_isLast) || (!isFirst && isEnabled(!isLast) && pairs[i].m_isMiddle)) {
                            text[-2] = pairs[i].m_to[0];
                            text[-1] = pairs[i].m_to[1];
                            break;
                        }
                    }
                }
            } else if (count == 3) {
                for (unsigned i = 0; i < TripleAmount; i++) {
                    if (text[-3] == triples[i].m_from[0] && text[-2] == triples[i].m_from[1] && text[-1] == triples[i].m_from[2]) {
                        int isFirst = text - name == 3;
                        int isLast = character == 0;
                        if ((isFirst && triples[i].m_isFirst) || (isLast && triples[i].m_isLast) || (!isFirst && isEnabled(!isLast) && triples[i].m_isMiddle)) {
                            text[-3] = triples[i].m_to[0];
                            text[-2] = triples[i].m_to[1];
                            text[-1] = triples[i].m_to[2];
                            break;
                        }
                    }
                }
            } else if (count > 6 && isOneOf(text[-7], 'S', 's') && text[-6] == 't' && text[-5] == 'r' && text[-4] == 'a' && text[-3] == 's' && text[-2] == 's'
                       && text[-1] == 'e') {
                if (isUnicode) {
                    text[-3] = 0xc3;
                    text[-2] = 0x9f;
                } else {
                    text[-3] = 0xdf;
                    text[-2] = 'e';
                    text--;
                    if (character) {
                        for (char *rest = text; *rest; rest++)
                            *rest = rest[1];
                    }
                }
            }
            *text = character;
            count = 0;
        } else {
            if (count) {
                if (size == 2) {
                    text[0] = 0xc0 | (letter >> 6 & 0x1f);
                    text[1] = 0x80 | (letter & 0x3f);
                } else {
                    *text = letter;
                }
            }
            count++;
        }
        text += size;
    } while (character);
}
