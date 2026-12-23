/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strlen=0x0804cc08 strnicmp=0x0804c2bc */
#include "mmiLibrary.h"

enum { MAX_TEXT = 224 };

struct SAreaSearch {
    int m_values[10];
};

extern const char s_empty[] __asm__("s_098a1da8");
extern const char s_startsWith[] __asm__("s_098a1dac");

extern "C" unsigned strlen(const char *text);
extern "C" int strnicmp(const char *first, const char *second, unsigned size);

int printText(char *text, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
int startAreaSearch(void *list, int first, int kind, const SKdvPoint *point, int distance, SAreaSearch *search)
    __asm__("FUN_08285680");
unsigned firstAreaName(void *list, SAreaSearch *search, const char *text, int flags) __asm__("FUN_08285a50");
unsigned nextAreaName(void *list, SAreaSearch *search) __asm__("FUN_0828571c");
int readAreaPosition(unsigned name, SKdvPoint *position) __asm__("FUN_082854bc");
unsigned nearestAreaName(void *list, const SKdvPoint *point, int distance, int kind, const char *text, int *nearestDistance)
    __asm__("FUN_08ed9e78");

unsigned nearestAreaName(void *list, const SKdvPoint *point, int distance, int kind, const char *text, int *nearestDistance)
{
    SAreaSearch search;
    SKdvPoint position[2];
    char buffer[MAX_TEXT];
    int length = -1;
    
    if (text)
        length = strlen(text);
    if (length > MAX_TEXT - 1)
        length = MAX_TEXT - 1;
    if (startAreaSearch(list, 0, kind, point, distance, &search) == -1)
        return NO_NAME;
    printText(buffer, MAX_TEXT, s_startsWith, text ? text : s_empty);
    unsigned name = firstAreaName(list, &search, buffer, 0);
    if (!isNameId(name))
        return NO_NAME;
    if (length > 0) {
        if (readNameText(name, buffer, length + 1)) {
            mmiTrace(&traceMmiError, s_mmiLibrary, 2895, name);
            return NO_NAME;
        }
        if (strnicmp(text, buffer, length)) {
            mmiTrace(&traceMmiWarning, s_mmiLibrary, 2896, name);
            return NO_NAME;
        }
    }
    unsigned nearest = name;
    readAreaPosition(name, position);
    int least = distance = pointDistance(point, position);
    for (name = nextAreaName(list, &search); isNameId(name); name = nextAreaName(list, &search)) {
        if (length > 0) {
            if (readNameText(name, buffer, length + 1) == -1)
                break;
            if (strnicmp(text, buffer, length))
                break;
        }
        readAreaPosition(name, position);
        distance = pointDistance(point, position);
        if (distance < least) {
            least = distance;
            nearest = name;
        }
    }
    if (nearestDistance)
        *nearestDistance = least;
    return nearest;
}
