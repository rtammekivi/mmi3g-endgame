#ifndef CLWTPOIDATABASE_H
#define CLWTPOIDATABASE_H

#pragma interface

#include "CISLitDatabaseIterator.h"
#include "CLwtPoiTileTarget.h"

class CLwtTileArea {
public:
    CLwtTileArea();
    void reset() __asm__("FUN_08301d58");
    int overlaps(const CLwtTileArea &other) const __asm__("FUN_08f2a114");
    int contains(int x, int y) const __asm__("FUN_08cd1464");

    int m_layer;
    int m_type;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
};

class CLwtPoiDatabase {
public:
    enum { MaximumDepth = 49, MaximumDistance = 40000000, NumberAmount = 100 };
    enum { RecordTypeTree = 33, RecordTreeNode = 34, RecordTile = 35 };
    enum Side { SideLeft = 0, SideRight = 1, SideBottom = 2, SideTop = 3, SideNone = 4 };

    CLwtPoiDatabase(void *database);

    int getTypes(int maximum, int *types) __asm__("FUN_08f2a1e8");
    int openType(int type, int isDetailed) __asm__("FUN_08f2a2d4");
    void readTile(CLwtPoiTileTarget *target) __asm__("FUN_08f2a400");
    int openTile(int x, int y, int isFirst, CLwtTileArea *area) __asm__("FUN_08f2a524");
    int searchNext(CLwtPoiTileTarget *target) __asm__("FUN_08f2a838");
    int searchFirst(int x, int y, CLwtPoiTileTarget *target) __asm__("FUN_08f2aa88");
    int getSearchedDistance() __asm__("FUN_08f2ab1c");
    int getDistance(int x, int y) __asm__("FUN_08f2ae94");
    int isNear(const CLwtTileArea &area, int distance) __asm__("FUN_08f2aefc");
    int searchTree(int depth, int distance, CLwtPoiTileTarget *target) __asm__("FUN_08f2afc0");
    void searchNear(int x, int y, int distance, CLwtPoiTileTarget *target) __asm__("FUN_08f2b0f8");
    int searchNumbers(int depth, int distance, int *amount, short *numbers, CLwtPoiTileTarget *target) __asm__("FUN_08f2b198");
    int searchAllTypes(int x, int y, int distance, CLwtPoiTileTarget *target) __asm__("FUN_08f2b448");

private:
    static int isNullLocation(const CISLitLocation *location) { return location->m_block < 0; }

    void *m_database;
    CISLitDatabaseIterator m_iterator;
    int m_type;
    int m_level;
    int m_isDetailed;
    CISLitLocation m_root;
    CISLitLocation m_tree;
    CLwtTileArea m_bounds;
    CLwtTileArea m_covered;
    int m_x;
    int m_y;
    int m_tileAmount;
    int m_poiAmount;
    CISLitLocation m_tileLocation;
    CLwtTileArea m_tileArea;
};

#endif
