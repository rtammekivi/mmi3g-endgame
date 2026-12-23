/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-builtin-strlen */
/* asmtree-syms: strlen=0x0804cc08 memset=0x0804b7cc */
#include "wayNames.h"

enum { TEXT_SIZE = 224 };

struct STraceChannel;

extern STraceChannel traceNames __asm__("d_09a5b694");
extern const char s_slash[] __asm__("s_098a2f64");
extern const char s_noShield[] __asm__("s_098a2f68");

extern "C" unsigned strlen(const char *text);
extern "C" void *memset(void *to, int value, unsigned size);

void nameTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
int guidanceLanguage() __asm__("FUN_08edb268");
void selectLanguages(SNameLanguages *languages, int count, int language) __asm__("FUN_08edcf18");
int readShields(char *text, int kind, SWayNames *names) __asm__("FUN_08edcb8c");
int formatShield(const SNameLanguages *languages, char *text, int size, unsigned twid, const SWayNames *names,
    const char *separator, void *selection) __asm__("FUN_08edd728");
char *nextToken(char **rest, char *text, const char *separators) __asm__("FUN_09389198");
void convertStreetName(int kind, char *text) __asm__("FUN_08edcbe0");

static inline int areBoth(int first, int second)
{
    return first & second;
}

void convertStreetName(int kind, char *text)
{
    SWayNames names;
    char part[TEXT_SIZE];
    char source[TEXT_SIZE];
    char *rest;
    SNameLanguages languages;
    if (text && strlen(text)) {
        unsigned length = 0;
        rest = 0;
        copyText(source, text, TEXT_SIZE);
        memset(text, 0, TEXT_SIZE);
        for (char *token = nextToken(&rest, source, s_slash); token; token = nextToken(&rest, 0, s_slash)) {
            if (areBoth(length != 0, length + 1 < TEXT_SIZE))
                appendText(text, s_slash, TEXT_SIZE);
            copyText(part, token, TEXT_SIZE);
            if (readShields(part, kind, &names) < 0) {
                nameTrace(&traceNames, s_noShield, part, kind);
            } else {
                selectLanguages(&languages, 5, guidanceLanguage());
                formatShield(&languages, part, TEXT_SIZE, 0, &names, s_slash, 0);
            }
            unsigned newLength = length + strlen(part);
            if (newLength < TEXT_SIZE) {
                appendText(text, part, TEXT_SIZE);
                length = newLength;
            }
        }
    }
}
