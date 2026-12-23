/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strlen=0x0804cc08 strtol=0x0804a400 stricmp=0x0804a764 strnicmp=0x0804c2bc */
#include "icbMessages.h"

enum { LEVEL_COUNT = 21, TEXT_SIZE = 341, LEVEL_OPTION = 6, LEVEL_LIST = -1, KEY_DOWN = '1', KEY_UP = '2' };

struct SDebugLevel {
    int m_id;
    char m_name[4];
};

extern const SDebugLevel s_levels[LEVEL_COUNT] __asm__("d_0989eae8");
extern const char s_characterTypes[] __asm__("d_098758f5");
extern int s_levelId __asm__("d_09a5bf88");
extern const char *s_levelName __asm__("d_09a5bf8c");
extern char s_levelText[] __asm__("d_09d29614");
extern const char s_global[] __asm__("s_0989eb90");
extern const char s_clear[] __asm__("s_0989eb98");
extern const char s_disable[] __asm__("s_0989eba0");
extern const char s_list[] __asm__("s_0989eba8");
extern const char s_levelEntry[] __asm__("s_0989ebb0");
extern const char s_levelFormat[] __asm__("s_0989ebb8");

extern "C" unsigned strlen(const char *text);
extern "C" int strtol(const char *text, char **end, int base);
extern "C" int stricmp(const char *first, const char *second);
extern "C" int strnicmp(const char *first, const char *second, unsigned size);

int debugLevel(int id) __asm__("FUN_08e854cc");
short levelOffset(int id) __asm__("FUN_08e8554c");
int setLevelOffset(int id, short offset) __asm__("FUN_08e85570");
void clearLevels() __asm__("FUN_08e855b4");
void disableLevels() __asm__("FUN_08e855d4");
const char *debugLevelCommand(const char *line, int key) __asm__("FUN_08ecb1e0");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isSpace(char character)
{
    unsigned type = s_characterTypes[(unsigned char)character];
    return type >> 3 & 1;
}

const char *debugLevelCommand(const char *line, int key)
{
    int isDone = 0;
    if (line && (line += LEVEL_OPTION)) {
        while (isSpace(*line))
            line++;
        s_levelId = 0;
        s_levelName = s_global;
        if (!stricmp(line, s_clear)) {
            clearLevels();
            isDone = 1;
        }
        if (!stricmp(line, s_disable)) {
            disableLevels();
            isDone = 1;
        }
        if (!stricmp(line, s_list) || isDone) {
            int left = TEXT_SIZE - 1;
            char *text = s_levelText;
            for (unsigned i = 0; areBoth(left != 0, i < LEVEL_COUNT); i++) {
                if (i) {
                    left--;
                    *text++ = ' ';
                }
                formatText(text, left, s_levelEntry, s_levels[i].m_name, levelOffset(s_levels[i].m_id));
                int length = strlen(text);
                left -= length;
                text += length;
            }
            *text = 0;
            s_levelId = LEVEL_LIST;
            return s_levelText;
        }
        for (unsigned i = 0; i < LEVEL_COUNT; i++) {
            const char *name = s_levels[i].m_name;
            int length = strlen(name);
            if (!strnicmp(line, name, length)) {
                s_levelId = s_levels[i].m_id;
                s_levelName = name;
                line += length;
                break;
            }
        }
        if (s_levelId) {
            while (isSpace(*line))
                line++;
            if (*line)
                setLevelOffset(s_levelId, strtol(line, 0, 0));
        }
    } else {
        if (s_levelId < 0)
            return 0;
        if (s_levelId > 0) {
            short offset = levelOffset(s_levelId);
            switch (key) {
            case KEY_DOWN:
                setLevelOffset(s_levelId, offset - 1);
                break;
            case KEY_UP:
                setLevelOffset(s_levelId, offset + 1);
                break;
            }
        }
    }
    int level = debugLevel(s_levelId);
    int offset = levelOffset(s_levelId);
    formatText(s_levelText, TEXT_SIZE, s_levelFormat, s_levelName, level, offset);
    return s_levelText;
}
