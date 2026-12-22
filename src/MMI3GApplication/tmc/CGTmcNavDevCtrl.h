#ifndef CGTMCNAVDEVCTRL_H
#define CGTMCNAVDEVCTRL_H

#pragma interface

#include "CSGNavClientBase.h"

void *hbMemset(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");
void *hbMemcpy(void *destination, const void *source, unsigned size) __asm__("FUN_08049910");
int hbMemcmp(const void *left, const void *right, unsigned size) __asm__("FUN_0804b44c");

class CNaviCoordinates {
public:
    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");

private:
    int m_longitude;
    int m_latitude;
};

class CNavPositionState {
public:
    const CNaviCoordinates &coordinates() const __asm__("FUN_080f905e");
};

class CTmcReferencePosition {
public:
    CTmcReferencePosition() {}
    CTmcReferencePosition(int x, int y);
    CTmcReferencePosition &operator=(const CTmcReferencePosition &other)
    {
        hbMemcpy(this, &other, sizeof(*this));
        return *this;
    }
    int operator==(const CTmcReferencePosition &other) const { return hbMemcmp(this, &other, sizeof(*this)) == 0; }

    int m_x;
    int m_y;
    int m_8;
};

class CTmcReferenceSource {
public:
    CTmcReferenceSource();
    virtual int update(CTmcReferencePosition &position) __asm__("FUN_080f8f44");
    virtual int updateDistance(int &distance) __asm__("FUN_080f8f88");
    virtual void referencePosition(CTmcReferencePosition &position);
    virtual void referenceDistance(int &distance);
};

class CGTmcNavDevCtrl : public CSGNavClientBase {
public:
    CGTmcNavDevCtrl(int minimumDistance);
    virtual ~CGTmcNavDevCtrl();
    void onRouteDistanceUpdate(const int &distance, const int &state) __asm__("FUN_080f9234");
    void onPositionUpdate(const CNavPositionState &position, const int &state) __asm__("FUN_080f9160");
    virtual void onReferenceChanged(const CTmcReferencePosition &position);
    virtual void onRouteDistanceChanged(int distance);
    virtual void setMinimumDistance(int distance);

protected:
    CTmcReferencePosition m_reference;
    CTmcReferencePosition m_current;
    int m_minimumDistance;
    int m_distance;
    int m_routeDistance;
};

#endif
