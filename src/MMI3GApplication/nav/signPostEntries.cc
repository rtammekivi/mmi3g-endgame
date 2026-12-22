/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CSignVectorC1Ei=0x082c2638 _ZN11CSignVectorD1Ev=0x0828c6e4 */
#pragma interface
#include "rgTrace.h"

struct SStreetName {
    char m_text[224];
};

struct SSign {
    int m_name;
    int m_kind;
};

class CSignVector {
public:
    CSignVector(int kind);
    ~CSignVector();

    int read(int vector, void (*filter)()) __asm__("FUN_082c26d0");
    const SSign *at(unsigned int index) __asm__("FUN_0828e308");
    unsigned int count() __asm__("FUN_0828e2f4");
    int readName(unsigned int index, SStreetName *name) __asm__("FUN_082c23ec");

    int m_0[67];
};

struct SSignPostEntry {
    char m_direction;
    char m_kind;
    int m_name;
    char m_text[224];
};

struct SSignPost {
    int m_0;
    char m_exit[224];
    char m_isNumber;
    short m_count;
    SSignPostEntry m_entries[4];
};

extern const char s_unknown[] __asm__("s_0945bf84");

void clearName(SStreetName *name) __asm__("FUN_0828a580");
void acceptSign() __asm__("FUN_0828c704");
const char *plainText(const SStreetName *name) __asm__("FUN_08289e2c");
char *copyText(char *target, const char *text) __asm__("FUN_08048cd0");
int hasNumber(const SStreetName *name, int position) __asm__("FUN_08290d3c");
short calc_sign_post(void *unused, int vector, SSignPost *signPost, char direction, unsigned char kind) __asm__("FUN_08290d84");

short calc_sign_post(void *unused, int vector, SSignPost *signPost, char direction, unsigned char kind)
{
    if (!signPost)
        return 0;
    SStreetName name;
    clearName(&name);
    CSignVector signs(2);
    signPost->m_count = 0;
    if (signs.read(vector, acceptSign)) {
        int isFirst = 1;
        for (unsigned int i = 0; i < signs.count(); i++) {
            switch (signs.at(i)->m_kind) {
            case 5:
                if (signPost->m_count <= 3) {
                    SSignPostEntry *entry = &signPost->m_entries[signPost->m_count];
                    entry->m_name = signs.at(i)->m_name;
                    entry->m_direction = direction;
                    entry->m_kind = kind;
                    entry->m_text[0] = 0;
                    if (isFirst) {
                        isFirst = 0;
                        entry->m_direction = direction | 0x80;
                    }
                    if (signs.readName(i, &name))
                        copyText(entry->m_text, plainText(&name));
                    signPost->m_count++;
                }
                break;
            case 6:
                if (signs.readName(i, &name)) {
                    copyText(signPost->m_exit, plainText(&name));
                    signPost->m_isNumber = hasNumber(&name, 0) || hasNumber(&name, 1);
                }
                break;
            default:
                rgTrace(&traceSpeech, s_unknown, signs.at(i)->m_kind);
                break;
            }
        }
    }
    return signPost->m_count;
}
