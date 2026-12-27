/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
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

extern "C" void *memset(void *d, int c, unsigned int n) __asm__("FUN_0804b7cc");
extern "C" int memcmp(const void *a, const void *b, unsigned int n) __asm__("FUN_0804b0cc");
extern "C" int abs(int value) __asm__("FUN_08049574");

extern const char s_listName[] __asm__("s_094629a8");

int readInt(const unsigned char *data) __asm__("FUN_082afc1c");
int pointDistance(const SNavPoint *first, const SNavPoint *second) __asm__("FUN_0827c6ac");
unsigned int headingDifference(int first, int second) __asm__("FUN_082afd5c");
int findNews(const unsigned char *list, const SNavPoint *position, int from, int to, SNewsIterator *news) __asm__("FUN_082afc48");
int nextNews(SNewsIterator *news) __asm__("FUN_082afdac");

static inline int isEither(int first, int second)
{
    return first | second;
}

int findNews(const unsigned char *list, const SNavPoint *position, int from, int to, SNewsIterator *news)
{
    if (!isScenicRoute(currentOptions()))
        return 0;
    if (isEither(!list, !position) || !news)
        return 0;
    memset(news, 0, sizeof(*news));
    if (memcmp(list, s_listName, 8))
        return 0;
    if ((unsigned int)readInt(list + 8) <= 27)
        return 0;
    int left = readInt(list + 14) - 40;
    int x = position->m_x;
    if (x < left)
        return 0;
    int bottom = readInt(list + 18) - 10;
    int y = position->m_y;
    if (y < bottom)
        return 0;
    if (x > readInt(list + 22) + 40)
        return 0;
    if (y > readInt(list + 26) + 10)
        return 0;
    news->m_next = list + 30;
    news->m_data = 0;
    news->m_flags[1] = list[12];
    news->m_flags[0] = list[13];
    news->m_position = *position;
    news->m_from = from;
    news->m_to = to;
    return 1;
}

int nextNews(SNewsIterator *news)
{
    if (!isScenicRoute(currentOptions()))
        return 0;
    if (!news)
        return 0;
    const unsigned char *data = news->m_next;
    if (!data)
        return 0;
        for (;;) {
            unsigned short length = data[0] << 8;
            length += data[1];
            if (!length) {
                news->m_next = 0;
                news->m_data = 0;
                return 0;
            }
            const unsigned char *end = data + length;
            data += 2;
            SNavPoint point;
            point.m_x = readInt(data);
            if (abs(news->m_position.m_x - point.m_x) > 40) {
                data = end;
                continue;
            }
            data += 4;
            point.m_y = readInt(data);
            if (abs(news->m_position.m_y - point.m_y) > 10) {
                data = end;
                continue;
            }
            data += 4;
            ((char *)&point.m_z)[0] = 0;
            ((short *)&point.m_z)[1] = ((short *)&news->m_position.m_z)[1];
            if (pointDistance(&point, &news->m_position) > 10) {
                data = end;
                continue;
            }
            if (news->m_flags[1] & 128) {
                unsigned char heading = *data++;
                if (heading != 255 && news->m_from >= 0 && headingDifference(heading, news->m_from) > 5) {
                    data = end;
                    continue;
                }
            }
            if ((news->m_flags[1] >> 6) & 1) {
                unsigned char heading = *data++;
                if (heading != 255 && news->m_to >= 0 && headingDifference(heading, news->m_to) > 5) {
                    data = end;
                    continue;
                }
            }
            news->m_next = end;
            news->m_data = data;
            return 1;
        }
}
