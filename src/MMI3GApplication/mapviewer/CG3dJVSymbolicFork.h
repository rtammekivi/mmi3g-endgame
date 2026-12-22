#ifndef CG3DJVSYMBOLICFORK_H
#define CG3DJVSYMBOLICFORK_H

#pragma interface

#include "CG3dJVSegmentBase.h"

class CG3dJVSymbolicDoubleExit {
public:
    CG3dJVSymbolicDoubleExit(int isSecond);
    virtual ~CG3dJVSymbolicDoubleExit();
    virtual int calculate(const void *symbol) __asm__("FUN_080ca28c");
    virtual void draw(const CGMapSymbolicJVStyleDB *style, const void *options) __asm__("FUN_080ca2b8");
    void setSideStreets(const void *symbol, unsigned char before, unsigned char after, unsigned char side)
        __asm__("FUN_080c6d5c");
    void getPoints(CG3dVertex *leftStart, CG3dVertex *rightStart, CG3dVertex *leftEnd, CG3dVertex *rightEnd,
                   CG3dVertex *leftSide, CG3dVertex *rightSide) const __asm__("FUN_080ca310");

private:
    void drawStreet(const CGMapSymbolicJVStyleDB *style, int isBorder, const void *options) __asm__("FUN_080c8f44");

    int m_isSecond;
    int m_8[736];
    CG3dJVSegmentBase *m_tunnel;
    int m_b8c[4];
    unsigned char m_sideStreetsBefore;
    unsigned char m_sideStreetsAmount;
    unsigned char m_side;
    int m_ba0[2];
    CG3dVertex m_leftStart;
    CG3dVertex m_leftEnd;
    CG3dVertex m_leftSide;
    CG3dVertex m_rightSide;
    CG3dVertex m_rightStart;
    CG3dVertex m_rightEnd;
};

class CG3dJVLaneSelection {
public:
    CG3dJVLaneSelection();

private:
    int m_0[7];
};

class CG3dJVSymbolicFork : public CG3dJVSegmentBase {
public:
    CG3dJVSymbolicFork(int isSecond);
    virtual void release() __asm__("FUN_080ccf04");
    virtual void draw(CG3dJVScene *scene, const void *style) __asm__("FUN_080cc38c");
    virtual void drawBorder(const CGMapSymbolicJVStyleDB *style) __asm__("FUN_080cbd7c");
    int addTo(CG3dJVDrawList *drawList) const __asm__("FUN_080cbc88");

private:
    enum { ArrowAmount = 13, LineAmount = 2, LaneAmount = 20 };

    unsigned short m_amount;
    unsigned short m_leftAmount;
    unsigned short m_rightAmount;
    CG3dVertex m_points[LineAmount];
    CG3dPolyline m_line;
    CG3dVertex m_arrow[ArrowAmount];
    unsigned m_arrowAmount;
    CG3dJVSymbolicDoubleExit m_leftExit;
    CG3dJVSymbolicDoubleExit m_rightExit;
    CG3dJVLaneSelection m_selection;
    int m_isDouble;
    int m_isSecond;
    CGLineStipple m_lanes[LaneAmount];
    CG3dJVLaneState m_state;
};

#endif
