#ifndef CISPOSPATH_H
#define CISPOSPATH_H

#pragma interface

#include "CISPos.h"

struct SXacRoad {
    int m_vid;
    CISPosGeo m_end;
    UInt32 m_class;
    UInt32 m_flags;
    UInt32 m_guidance;
    UInt32 m_28;
    short m_carrier;
    short m_34;
    int m_36;
    int m_40;
    int m_length;
    int m_48;
    short m_direction;
    signed char m_isForward;
    signed char m_55;
};

struct SXacLink {
    CISPosGeo m_start;
    SXacRoad m_road;
};

struct SXacRoads {
    enum { MaximumAmount = 12 };

    short m_amount;
    SXacRoad m_roads[MaximumAmount];
};

struct SXacJunction {
    SXacLink m_link;
    SXacRoads m_roads;
};

class CISPosPathAttributes : public IPathAttributes {
public:
    CISPosPathAttributes(const SXacLink *link);

    virtual int getClass() __asm__("FUN_08ee9898");
    virtual int getState() __asm__("FUN_08ee98e4");
    virtual int get8() __asm__("FUN_08ee998c");
    virtual int get12() __asm__("FUN_08ee99e4");
    virtual int isClosed(int isReverse) __asm__("FUN_08ee9930");
    virtual int get20() __asm__("FUN_08ee99fa");
    virtual int get24() __asm__("FUN_08ee9a16");
    virtual int get28() __asm__("FUN_08ee9a2e");
    virtual int get32() __asm__("FUN_08ee9a44");
    virtual int isTunnel() __asm__("FUN_08ee9a5a");
    virtual int get40() __asm__("FUN_08ee9a76");
    virtual int get44() __asm__("FUN_08ee9a8e");
    virtual int get48() __asm__("FUN_08ee9aa8");
    virtual int get52() __asm__("FUN_08ee9ae0");
    virtual int get56() __asm__("FUN_08ee9ac8");

private:
    const SXacLink *m_link;
};

class CISPosPath : public IPath {
public:
    CISPosPath();
    virtual ~CISPosPath();
    virtual int get8() __asm__("FUN_08ee9dac");
    virtual const CISPosTwid &getTwid() __asm__("FUN_08ee9b48");
    virtual CISPosXY getStart() __asm__("FUN_08ee9b5c");
    virtual CISPosXY getEnd() __asm__("FUN_08ee9b7c");
    virtual CISPosXY getPoint(float offset) __asm__("FUN_08eea098");
    virtual float getNearestOffset(const CISPosXY &position) __asm__("FUN_08ee9b9c");
    virtual float getHeadingOffset(const CISPosXY &position, float heading) __asm__("FUN_08ee9bf4");
    virtual float getOffset(CISPosXY position, CISPosXY &foot, float heading, float &distance) __asm__("FUN_08eea0d8");
    virtual float getLength() __asm__("FUN_08ee9c4c");
    virtual float getStartAngle() __asm__("FUN_08ee9c70");
    virtual float getEndAngle() __asm__("FUN_08ee9cb0");
    virtual float getAngle(float offset) __asm__("FUN_08ee9cc4");
    virtual IPathAttributes *getAttributes() __asm__("FUN_08ee9cd8");
    virtual int getCarrier() __asm__("FUN_08ee9cea");
    virtual char *trace(char *buffer, int size) __asm__("FUN_08eeaa74");

    static void *operator new(unsigned size, void *memory) throw() __asm__("FUN_08ee9b10");
    static void operator delete(void *memory) __asm__("FUN_08ee9df8");
    static void operator delete(void *, void *) {}

    SXacLink *getLink() __asm__("FUN_08ee9e20");
    void updateTwid() __asm__("FUN_08ee9e58");

private:
    SXacLink m_link;
    CISPosPathAttributes m_attributes;
    CISPosTwid m_twid;
};

class CISPosJunction : public IPathJunction {
public:
    CISPosJunction();
    CISPosJunction(const CISPosJunction &other);
    virtual ~CISPosJunction();
    virtual int get8() __asm__("FUN_08ee9f94");
    virtual int getAmount() __asm__("FUN_08ee9ee4");
    virtual IPath *getPath(int index) __asm__("FUN_08ee9ef6");
    virtual void filter(int (*accept)(IPath *path, void *context), void *context) __asm__("FUN_08eeabc0");
    virtual void remove(int index) __asm__("FUN_08eea754");
    virtual char *trace(char *buffer, int size) __asm__("FUN_08eeac18");

    static void *operator new(unsigned size, void *memory) throw() __asm__("FUN_08ee9eac");
    static void operator delete(void *memory) __asm__("FUN_08eea070");
    static void operator delete(void *, void *) {}

    int load(int vid, int isReverse) __asm__("FUN_08eea628");

private:
    enum { MaximumAmount = 13 };

    short m_amount;
    CISPosPath m_paths[MaximumAmount];
};

class CISPosXacMap : public IPathMap {
public:
    virtual IPath *getFirst(CISPosXY minimum, CISPosXY maximum) __asm__("FUN_08eea398");
    virtual IPath *getNext() __asm__("FUN_08eea464");
    virtual IPathJunction *getJunction(int vid, int isReverse) __asm__("FUN_08eea6e4");
    virtual int get12() __asm__("FUN_08ede584");
    virtual IPath *getPath(int vid, int isReverse) __asm__("FUN_08eea5a0");

private:
    int m_search[1];
};

#endif
