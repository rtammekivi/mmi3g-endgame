/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memcpy=0x08049910 sprintf=0x0804bf58 */
#include "mmiMost.h"

typedef struct SMostPoi {
    char m_0[360];
    int m_location[4];
    int m_isRemoved;
} SMostPoi;

typedef struct SMostPoiPage {
    int m_0;
    int m_owner;
    int m_entry;
    int m_way;
    int m_y;
} SMostPoiPage;

typedef struct SMostDistancePage {
    int m_0;
    int m_owner;
    int m_entry;
    int m_way;
    signed char m_heading;
    int m_target[3];
} SMostDistancePage;

typedef struct SMostPagerCache SMostPagerCache;
typedef struct CLwtLitAccess CLwtLitAccess;
typedef struct CISLitDatabaseIterator CISLitDatabaseIterator;

extern const char s_position[] __asm__("s_09a1f3a8");
extern signed char commandLetter __asm__("d_09a5fa54");

enum { POSITION_COMMAND = 124 };

void *memcpy(void *target, const void *source, unsigned size);
int sprintf(char *text, const char *format, ...);
CLwtLitAccess *getLwtLitAccess(void) __asm__("FUN_08f0953c");
CISLitDatabaseIterator *getLitIterator(CLwtLitAccess *access) __asm__("FUN_08f07100");
const int *getLitTileArea(CISLitDatabaseIterator *iterator) __asm__("FUN_0822c408");
int positionLitIterator(CISLitDatabaseIterator *iterator, const void *location, const void *list, int mode)
    __asm__("FUN_0822c434");
int initScale(STmcPosition *position) __asm__("FUN_0827c314");
void getWayEnd(const void *from, const void *to, int *way, short *heading) __asm__("FUN_0827c708");
int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
int sendPagerText(SMostPoiPage *page, const char *text, int a, int b) __asm__("FUN_0938a890");
void registerPagerCache(SMostPagerCache *cache, int *entry, int owner) __asm__("FUN_0938b4f8");

int showPoiPosition(SMostPoiPage *page, const SMostPoi *poi, SMostPagerCache *cache) __asm__("FUN_09391fb4");
void sendPosition(SMostPoiPage *page, int a, int b, const void *position) __asm__("FUN_0939207c");
void showDistance(SMostDistancePage *page, SMostPagerCache *cache, const STmcPosition *position) __asm__("FUN_09392100");
int showPoiDistance(SMostDistancePage *page, const SMostPoi *poi, SMostPagerCache *cache) __asm__("FUN_093921b8");

int showPoiPosition(SMostPoiPage *page, const SMostPoi *poi, SMostPagerCache *cache)
{
    int isShown = 0;
    CISLitDatabaseIterator *iterator = getLitIterator(getLwtLitAccess());
    int isRemoved = poi->m_isRemoved;
    if (!isRemoved && iterator) {
        if (positionLitIterator(iterator, poi->m_location, 0, 0)) {
            page->m_way = getLitTileArea(iterator)[0];
            page->m_y = getLitTileArea(iterator)[1];
            registerPagerCache(cache, &page->m_entry, page->m_owner);
            isShown = 1;
        }
    }
    return isShown;
}

void sendPosition(SMostPoiPage *page, int a, int b, const void *position)
{
    char text[32];
    int longitude;
    int latitude;
    memcpy(&page->m_entry, position, 12);
    convertCoordinates(3, page->m_way, page->m_y, 5, &longitude, &latitude);
    sprintf(text, s_position, commandLetter, POSITION_COMMAND, longitude, latitude);
    sendPagerText(page, text, a, b);
}

void showDistance(SMostDistancePage *page, SMostPagerCache *cache, const STmcPosition *position)
{
    int way;
    short heading;
    getWayEnd(position, page->m_target, &way, &heading);
    page->m_way = (way + 5) / 10;
    *(signed char *)&page->m_heading = (heading * 256 + 69300) / 360;
    registerPagerCache(cache, &page->m_entry, page->m_owner);
}

int showPoiDistance(SMostDistancePage *page, const SMostPoi *poi, SMostPagerCache *cache)
{
    int isShown = 0;
    CISLitDatabaseIterator *iterator = getLitIterator(getLwtLitAccess());
    int isRemoved = poi->m_isRemoved;
    if (!isRemoved && iterator) {
        if (positionLitIterator(iterator, poi->m_location, 0, 0)) {
            STmcPosition position = tmcNoPosition;
            position.m_x = getLitTileArea(iterator)[0];
            position.m_y = getLitTileArea(iterator)[1];
            initScale(&position);
            showDistance(page, cache, &position);
            isShown = 1;
        }
    }
    return isShown;
}
