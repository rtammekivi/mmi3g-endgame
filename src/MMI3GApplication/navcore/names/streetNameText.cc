/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strlen=0x0804cc08 strcpy=0x08048cd0 strrchr=0x0804a550 strcat=0x0804a8ec */
#include "wayNames.h"

enum { MAX_NAMES = 32, IS_WAY = 0x7ffe, NAME_KIND_EXIT = 3, NAME_KIND_NUMBER = 6, NAME_KIND_OVERSEAS_EXIT = 12 };
enum { NUMBER_SIZE = 20, CHARACTER_SPACE = 3 };

struct SStreetName {
    int m_id;
    char m_unknown4[40];
    char m_text[224];
};

extern const char s_characterTypes[] __asm__("d_098758f5");
extern const char s_open[] __asm__("s_098a3c6c");
extern const char s_close[] __asm__("s_098a3c70");
extern const char s_empty[] __asm__("d_098a3c74");

extern "C" unsigned strlen(const char *text);
extern "C" char *strcpy(char *to, const char *from);
extern "C" char *strrchr(const char *text, int character);
extern "C" char *strcat(char *to, const char *from);

int findNameIds(unsigned way, int language, int size, short *count, int *ids, int *kinds) __asm__("FUN_08274558");
int readStreetName(int id, SStreetName *name) __asm__("FUN_082799ec");
int parseExitNumber(const char *text, int mode) __asm__("FUN_08edb688");
int streetNameOfWay(const SNameLanguages *languages, char *text, unsigned size, unsigned way, const char *separator,
    void *selection) __asm__("FUN_08edd7e0");
int readStreetText(const SNameLanguages *languages, unsigned way, const char *separator, unsigned knownWay,
    int knownCount, const char *knownText, unsigned *textWay, int *count, char *text, unsigned size)
    __asm__("FUN_08edd868");

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isSpace(char character)
{
    unsigned type = s_characterTypes[(unsigned char)character];
    return type >> CHARACTER_SPACE & 1;
}

int readStreetText(const SNameLanguages *languages, unsigned way, const char *separator, unsigned knownWay,
    int knownCount, const char *knownText, unsigned *textWay, int *count, char *text, unsigned size)
{
    int ids[MAX_NAMES];
    int kinds[MAX_NAMES];
    char number[NUMBER_SIZE];
    SStreetName name;
    short nameCount;
    if (areBoth((way & IS_WAY) != 0, knownText != 0) && areBoth(way == knownWay, knownCount != 0)) {
        if (textWay)
            *textWay = knownWay;
        if (count)
            *count = knownCount;
        copyText(text, knownText, size);
    } else if ((way & IS_WAY) && !streetNameOfWay(languages, text, size, way, separator, 0)) {
        if (textWay)
            *textWay = way;
        if (count)
            *count = 1;
        if (*text) {
            int isExit = 0;
            number[0] = 0;
            if (!findNameIds(way, 2, MAX_NAMES, &nameCount, ids, kinds)) {
                for (int i = 0; i < nameCount; i++) {
                    if (kinds[i] == NAME_KIND_NUMBER && !readStreetName(ids[i], &name))
                        copyText(number, name.m_text, NUMBER_SIZE);
                    if (isEither(kinds[i] == NAME_KIND_EXIT, kinds[i] == NAME_KIND_OVERSEAS_EXIT))
                        isExit = 1;
                }
                if (isExit && number[0] && parseExitNumber(number, 1)) {
                    char *end = strrchr(text, '(');
                    if (end && parseExitNumber(end + 1, 2) > 0) {
                        while (end > text && isSpace(end[-1]))
                            end--;
                        *end = 0;
                    }
                    if (strlen(number) + strlen(text) + 3 < size) {
                        strcat(text, s_open);
                        strcat(text, number);
                        strcat(text, s_close);
                    }
                }
            }
        }
    } else {
        if (textWay)
            *textWay = 0;
        if (count)
            *count = 1;
        strcpy(text, s_empty);
    }
    return 0;
}
