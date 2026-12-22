#ifndef CGMAPMANEUVER_H
#define CGMAPMANEUVER_H

#include "CHBList.h"

struct CGMapManeuver {
    short m_id;
    int m_type;
    short m_alternativeId;
    int m_distance;
    int m_longitude;
    int m_latitude;
    int m_angle;
    int m_state;
    int m_isValid;
    int m_isVisible;
    int m_isEnabled;
    int m_isActive;

    CGMapManeuver() : m_id(0), m_type(0), m_alternativeId(0), m_distance(0), m_longitude(0), m_latitude(0), m_angle(0), m_state(0), m_isValid(1), m_isVisible(1), m_isEnabled(1), m_isActive(1) {}
    CGMapManeuver &operator=(const CGMapManeuver &other) __asm__("FUN_08d31916");
};

template <> void hbListCopy(CGMapManeuver *dst, const CGMapManeuver *src, int n);
template <> CHBList<CGMapManeuver>::CHBList();
template <> CHBList<CGMapManeuver>::~CHBList();
template <> CGMapManeuver &CHBList<CGMapManeuver>::operator[](int i);
template <> CHBList<CGMapManeuver> &CHBList<CGMapManeuver>::operator=(const CHBList &other);
template <> void CHBList<CGMapManeuver>::resize(int n, const CGMapManeuver &fill);

#endif
