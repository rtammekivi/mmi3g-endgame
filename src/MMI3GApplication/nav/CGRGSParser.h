#ifndef CGRGSPARSER_H
#define CGRGSPARSER_H

#pragma interface

#include "CHBList.h"

class CNavManeuver;

class CRGSElement {
public:
    enum { COUNTRY_ROAD = 13, SIDE_ROAD = 129, SIDE_ROAD_END = 130 };

    CRGSElement();
    ~CRGSElement();

    unsigned m_kind;
    unsigned char m_direction;
    unsigned char m_attributes;
};

class CRGSSymbol {
public:
    CRGSSymbol();

    int m_kind;
    unsigned m_mainDirection;
    unsigned m_entryDirection;
    unsigned m_sideRoads;
    unsigned m_blockedRoads;
    unsigned m_roadsBefore;
    unsigned m_blockedRoadsBefore;
    unsigned m_segmentCount;
    int m_exitNumber;
    short m_maneuverId;
};

struct CRGSElementArray {
    enum { MAX_ELEMENTS = 30 };

    CRGSElement m_items[MAX_ELEMENTS];
};

class CGRGSParser {
public:
    CGRGSParser() __asm__("FUN_080d0e08");
    virtual ~CGRGSParser();
    virtual void parse(const CNavManeuver &maneuver);
    virtual void createSymbols(unsigned count) __asm__("FUN_080d11dc");
    virtual int isMainElement(const CRGSElement *element);
    virtual int createSymbol(const CRGSElement *elements, int count, CRGSSymbol &symbol);
    virtual int createRoundaboutExit(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol, int isRight) __asm__("FUN_080d0c78");
    virtual int createCrossing(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol) __asm__("FUN_080d0024");
    virtual int createExit(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol, int isRight) __asm__("FUN_080d0610");
    virtual int createRoundabout(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol, int isRight) __asm__("FUN_080d04b0");
    virtual int createRoundaboutEntry(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol, int isRight) __asm__("FUN_080d0bb8");
    virtual int createFork(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol, int isRight) __asm__("FUN_080d06d0");

private:
    int addRoundaboutRoads(const CRGSElement *elements, int count, int index, CRGSSymbol &symbol, unsigned char direction, unsigned char entry, int isRight) __asm__("FUN_080d0900");

    CHBList<CRGSSymbol> m_symbols;
    unsigned m_symbolCount;
    int m_combinesTurns;
    int m_combinesCrossings;
    unsigned m_turnSegments[3];
    unsigned m_roundaboutSegments[3];
    unsigned m_crossingSegments[3];
    unsigned m_arrowSegments[3];
    unsigned m_mergeSegments[3];
    unsigned m_exitSegments[3];
    unsigned m_forkSegments[3];
    unsigned m_uTurnSegments[3];
    unsigned m_circleSegments[3];
    int m_showsAllRoads;
    int m_rotatesEntry;
    int m_184;
    int m_usesLaneForks;
    unsigned short m_maneuverId;
    CRGSElementArray m_elements;
    unsigned m_elementCount;
    int m_symbolIndex;
};

#endif
