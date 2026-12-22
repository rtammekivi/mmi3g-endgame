#ifndef CGMAPRESTRICTION_H
#define CGMAPRESTRICTION_H

#include "CHBList.h"
#include "CHBString.h"

struct CNavPosition {
    int m_longitude;
    int m_latitude;

    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");
};

struct CGMapPosition;

struct CNavGeoPosition : CNavPosition {
    CNavGeoPosition();
    CNavGeoPosition(const CGMapPosition &position);
    CNavGeoPosition(const int &longitude, const int &latitude);
    CNavGeoPosition(const CNavGeoPosition &other);
    ~CNavGeoPosition();
    CNavGeoPosition &operator=(const CNavGeoPosition &other) __asm__("FUN_08340678");
    int operator==(const CNavGeoPosition &other) const __asm__("FUN_08340448");
    CGMapPosition toPosition() const __asm__("FUN_08d67040");
    CHBString toString() const __asm__("FUN_08340560");
    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");
};

struct CGMapObjectFlag {
    CGMapObjectFlag();
    CGMapObjectFlag(const int &id, const int &state);
    ~CGMapObjectFlag();
    CGMapObjectFlag &operator=(const CGMapObjectFlag &other) __asm__("FUN_08110c44");

    int m_id;
    int m_state;
};

struct CGMapObjectState {
    int m_state;
    int m_id;

    CGMapObjectState() : m_state(0), m_id(0) {}
};

struct CGMapRestrictionInfo {
    CGMapRestrictionInfo();
    CGMapRestrictionInfo &operator=(const CGMapRestrictionInfo &other) __asm__("FUN_08d66d00");
    int isStored() const { return m_type != 5; }

    int m_type;
    CNavGeoPosition m_position;
    unsigned m_state;
    unsigned m_id;
};

int indexOf(const CHBList<CGMapRestrictionInfo> &list, const CGMapRestrictionInfo &value) __asm__("FUN_081142c0");

struct CGMapRestriction {
    int m_x;
    int m_y;
    int m_type;
    short m_state;
    int m_id;

    CGMapRestriction() : m_x(0), m_y(0), m_type(1), m_state(0), m_id(0) {}
    CGMapRestriction(int x, int y, int type, unsigned short state, int id) : m_x(x), m_y(y), m_type(type), m_state(state), m_id(id) {}
    CGMapRestriction &operator=(const CGMapRestriction &other) __asm__("FUN_08d309fc");
};

template <> void hbListCopy(CGMapObjectState *dst, const CGMapObjectState *src, int n);
template <> void hbListCopy(CGMapRestriction *dst, const CGMapRestriction *src, int n);
template <> CHBList<CGMapObjectState>::CHBList();
template <> CHBList<CGMapObjectState>::~CHBList();
template <> void CHBList<CGMapObjectState>::append(const CGMapObjectState &value);
template <> CHBList<CGMapObjectFlag>::CHBList();
template <> CHBList<CGMapObjectFlag>::~CHBList();
template <> CHBList<CGMapObjectFlag> &CHBList<CGMapObjectFlag>::operator=(const CHBList<CGMapObjectFlag> &other);
template <> const CGMapObjectFlag &CHBList<CGMapObjectFlag>::operator[](int i) const;
template <> CGMapObjectFlag &CHBList<CGMapObjectFlag>::operator[](int i);
template <> void CHBList<CGMapObjectFlag>::reserve(int count);
template <> void CHBList<CGMapObjectFlag>::append(const CGMapObjectFlag &value);
template <> void CHBList<CGMapObjectFlag>::remove(int first, int last);
template <> void CHBList<CGMapObjectFlag>::insert(int index, int count, const CGMapObjectFlag *values);
template <> CHBList<CGMapRestriction>::CHBList();
template <> CHBList<CGMapRestriction>::~CHBList();
template <> void CHBList<CGMapRestriction>::append(const CGMapRestriction &value);
template <> const CGMapRestrictionInfo &CHBList<CGMapRestrictionInfo>::operator[](int i) const;
template <> CGMapRestrictionInfo &CHBList<CGMapRestrictionInfo>::operator[](int i);
template <> void CHBList<CGMapRestrictionInfo>::clear();
template <> void CHBList<CGMapRestrictionInfo>::append(const CGMapRestrictionInfo &value);
template <> void CHBList<CGMapRestrictionInfo>::remove(int first, int last);

#endif
