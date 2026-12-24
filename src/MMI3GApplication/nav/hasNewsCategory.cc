/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "navPoint.h"

struct SMutex;
struct SGuidanceOptions;

struct SNewsIterator {
    const unsigned char *m_data;
    const unsigned char *m_next;
    SNavPoint m_position;
    short m_from;
    short m_to;
    unsigned char m_flags[2];
    short m_26;
};

SGuidanceOptions *currentOptions() __asm__("FUN_0829ab84");
int isScenicRoute(SGuidanceOptions *options) __asm__("FUN_0829ad00");

extern SMutex newsMutex __asm__("d_09cb7c14");
extern const unsigned char *newsLists[] __asm__("d_09cb7c5c");

int headingToByte(int degrees) __asm__("FUN_082aff94");
int initMutex(SMutex *mutex) __asm__("FUN_08e88e3c");
int lock(SMutex *mutex, int timeout) __asm__("FUN_08e88eec");
int unlock(SMutex *mutex) __asm__("FUN_08e88ea8");
int findNews(const unsigned char *list, const SNavPoint *position, int from, int to, SNewsIterator *news) __asm__("FUN_082afc48");
int nextNews(SNewsIterator *news) __asm__("FUN_082afdac");
int readVarint(const unsigned char **data, int *length) __asm__("FUN_082afff4");
int hasNewsCategory(const SNavPoint *position, int from, int to, int category) __asm__("FUN_082b005c");

int hasNewsCategory(const SNavPoint *position, int from, int to, int category)
{
    SNewsIterator news;
    if (!isScenicRoute(currentOptions()))
        return 0;
    bool isFound = false;
    from = headingToByte(from);
    to = headingToByte(to);
    initMutex(&newsMutex);
    lock(&newsMutex, -1);
    for (unsigned int i = 0; !isFound && i <= 15 && newsLists[i]; i++) {
        if (findNews(newsLists[i], position, from, to, &news)) {
            while (!isFound && nextNews(&news)) {
                const unsigned char *data = news.m_data;
                if (news.m_data) {
                    int length = news.m_next - data;
                    if (!length) {
                        isFound = 1;
                    } else {
                        do {
                            if (readVarint(&data, &length) == category) {
                                isFound = 1;
                                break;
                            }
                        } while (length);
                    }
                } else {
                    isFound = 1;
                }
            }
        }
    }
    unlock(&newsMutex);
    return isFound;
}
