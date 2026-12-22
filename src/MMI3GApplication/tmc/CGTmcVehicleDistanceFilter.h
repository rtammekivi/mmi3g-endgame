#ifndef CGTMCVEHICLEDISTANCEFILTER_H
#define CGTMCVEHICLEDISTANCEFILTER_H

#pragma interface

#include "CGTmcCoordSortVector.h"
#include "CGTmcNavDevCtrl.h"
#include "CTmcTask.h"

class CGTmcVehicleDistanceFilter : public CGTmcNavDevCtrl, public CTmcTask {
public:
    CGTmcVehicleDistanceFilter(CTmcSharedMemory *memory, int minimumDistance, int halfSideLength, int priority,
                               CTmcTask *parent);
    virtual ~CGTmcVehicleDistanceFilter();
    virtual void onReferenceChanged(const CTmcReferencePosition &position) __asm__("FUN_08d60360");
    virtual void onRouteDistanceChanged(int distance);
    virtual void onUpdate(CTmcStorageIdUpdates &updates) __asm__("FUN_08d60984");
    virtual void setRegion(int halfSideLength, int interval, int isEnabled) __asm__("FUN_08d5ff54");
    virtual void refresh();
    virtual void applyRegion();
    virtual void forceUpdate();

private:
    void setHalfSideLength(int halfSideLength)
    {
        if (m_halfSideLength != halfSideLength) {
            m_halfSideLength = halfSideLength;
            applyRegion();
        }
    }
    void addUpdates(int type, const CTmcIdList &storageIds, CTmcStorageIdUpdates &updates) const __asm__("FUN_08d600e0");
    int isNear(int storageId, int end, CTmcStringList &reasons) const __asm__("FUN_08d60600");
    int insert(int storageId) __asm__("FUN_08d60774");
    void remove(int storageId) __asm__("FUN_08d5fe74");

    CGTmcRect m_rect;
    CGTmcCoordSortVector *m_coords;
    int m_halfSideLength;
    int m_isEnabled;
};

#endif
