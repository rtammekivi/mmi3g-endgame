#ifndef CGDBREFFINDER_H
#define CGDBREFFINDER_H

#pragma interface

#include "CGdbLineRef.h"

class CGdb;

class CGdbLineRefCache {
public:
    CGdbLineRefCache(int size);

    void clear() __asm__("FUN_08cad8f0");
    int addItem(int twid, const CGdbLineRef *references, int count) __asm__("FUN_08cadbb8");
    int getItem(int twid, CGdbLineRef *references) __asm__("FUN_08cadcb0");

    int m_0[5];
};

class CGdbMissingBlocks {
public:
    enum { BlockAmount = 8 };
    enum { NotFound = -1, NotComplete = -3 };

    int contains(unsigned block) const { return m_blocks[block % BlockAmount] == block; }
    void add(unsigned short block) __asm__("FUN_08cb6528");
    int find(unsigned twid, char level, CGdbLineRef *references, int maximumReferences) const __asm__("FUN_08cad6c4");
    int beginBlock(unsigned block, char level, int isKnown) __asm__("FUN_08cad388");
    void addTwid(unsigned short twid) __asm__("FUN_08cad4ac");
    void addLink() __asm__("FUN_08cad548");
    void addReference(const CGdbLineRef &reference) __asm__("FUN_08cad594");
    void endBlock() __asm__("FUN_08cad614");

    int m_0[29034];
    unsigned short m_blocks[BlockAmount];
};

struct TGdbRefFinderLine {
    unsigned m_twid;
    int m_x1;
    int m_y1;
    int m_x2;
    int m_y2;
    char m_isOdd;
};

class CGdbRefFinder {
public:
    enum { ResultNotLoaded = 1, ResultTooMany = 16, ResultMissing = 256 };
    enum { OptionWaitForData = 1, OptionUseCache = 2, OptionMetaRoute = 4, ResultError = 367, ResultLimitReached = 8 };
    enum { ResultTileMissing = 2, ResultBagMissing = 4, ResultAmbiguous = 32, ResultNotFound = 64, ResultByCoord = 128 };

    CGdbRefFinder(const TGdbRefFinderLine &line, short level, CGdbLineRef *references, int maximumReferences, CGdb *gdb,
                  CGdbLineRefCache *cache);

    int findByCoord(int options, int &referenceAmount) __asm__("FUN_08cb6578");
    int findByTwid(int options, int &referenceAmount, CGdbMissingBlocks *missingBlocks) __asm__("FUN_08cb6ee0");

    TGdbRefFinderLine m_line;
    short m_level;
    CGdbLineRef *m_references;
    int m_maximumReferences;
    CGdb *const m_gdb;
    CGdbLineRefCache *m_cache;
};

int findGdbReferences(CGdb *gdb, const TGdbRefFinderLine &line, short level, CGdbLineRef *references,
                      int maximumReferences, int loadAndWait, CGdbLineRefCache *cache) __asm__("FUN_08cb32dc");

#endif
