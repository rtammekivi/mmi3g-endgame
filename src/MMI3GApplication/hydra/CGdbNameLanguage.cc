/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: strncmp=0x0804b0cc */
#include "CGnTrace.h"

int compareText(const char *first, const char *second, __SIZE_TYPE__ size) __asm__("strncmp");
extern const char s_russian[] __asm__("s_099f39f0");

enum { LanguageMark = 31, NameEnd = '~' };

struct SGdbNameOptions {
    int isLanguageUsed() const { return !(m_value >> 1 & 1); }
    int isRussianSkipped() const { return m_value >> 3 & 1; }

    unsigned m_value;
};

void selectNameLanguage(SGdbNameOptions options, const char *&name, char *language) __asm__("FUN_0924cd1c");
void selectNameLanguage(SGdbNameOptions options, const char *&name, char *language)
{
    if (options.isLanguageUsed() && *name == LanguageMark) {
        if (options.isRussianSkipped() && compareText(name + 1, s_russian, 3) == 0) {
            const char *next = name + 1;
            while ((*next && *next != NameEnd) + 0) {
                if (*next == LanguageMark && compareText(next + 1, s_russian, 3) != 0) {
                    name = next;
                    break;
                }
                next++;
            }
        }
        if (language) {
            name++;
            *language++ = *name++;
            *language++ = *name++;
            *language++ = *name++;
            *language = 0;
        } else if (name[1] && name[2] && name[3]) {
            name += 4;
        }
    } else if (language) {
        *language = 0;
    }
}
