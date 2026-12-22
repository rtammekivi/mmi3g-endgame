#ifndef CGMAPRESTRICTION_H
#define CGMAPRESTRICTION_H

#include "CHBList.h"

struct CNavPosition {
    int m_longitude;
    int m_latitude;
};

struct CGMapObjectFlag {
    int m_id;
    int m_state;
};

struct CGMapObjectState {
    int m_state;
    int m_id;

    CGMapObjectState() : m_state(0), m_id(0) {}
};

struct CGMapRestrictionInfo {
    int m_type;
    CNavPosition m_position;
    int m_state;
    int m_id;
};

struct CGMapRestriction {
    int m_x;
    int m_y;
    int m_type;
    short m_state;
    int m_id;

    CGMapRestriction() : m_x(0), m_y(0), m_type(1), m_state(0), m_id(0) {}
    CGMapRestriction(int x, int y, int type, short state, int id) : m_x(x), m_y(y), m_type(type), m_state(state), m_id(id) {}
    CGMapRestriction &operator=(const CGMapRestriction &other) __asm__("FUN_08d309fc");
};

template <> void hbListCopy(CGMapObjectState *dst, const CGMapObjectState *src, int n);
template <> void hbListCopy(CGMapRestriction *dst, const CGMapRestriction *src, int n);
template <> CHBList<CGMapObjectState>::CHBList();
template <> CHBList<CGMapObjectState>::~CHBList();
template <> void CHBList<CGMapObjectState>::append(const CGMapObjectState &value);
template <> const CGMapObjectFlag &CHBList<CGMapObjectFlag>::operator[](int i) const;
template <> CHBList<CGMapRestriction>::CHBList();
template <> CHBList<CGMapRestriction>::~CHBList();
template <> void CHBList<CGMapRestriction>::append(const CGMapRestriction &value);
template <> const CGMapRestrictionInfo &CHBList<CGMapRestrictionInfo>::operator[](int i) const;

#endif
