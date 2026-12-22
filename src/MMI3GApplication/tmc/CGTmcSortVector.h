#ifndef CGTMCSORTVECTOR_H
#define CGTMCSORTVECTOR_H

#pragma interface

#include "CGTmcNavDevCtrl.h"
#include "CTmcStorage.h"
#include "CTmcTask.h"

int hbListCheck(int code, int line) __asm__("FUN_08084858");

class CGTmcFilterVector {
public:
    CGTmcFilterVector();
    ~CGTmcFilterVector();
    int count() const { return m_count; }
    int isValid(int index, int line) const
    {
        if (index < 0 || index >= m_count)
            return hbListCheck(0, line);
        else if (index >= 0 && index < m_count)
            return 1;
        return 0;
    }
    CTmcStorageBase *&at(int index) __asm__("FUN_0805f3e4");
    int find(CTmcStorageBase *const &filter) const __asm__("FUN_0807be4c");
    int indexOf(CTmcStorageBase *filter) const { return find(filter); }
    void set(int index, CTmcStorageBase *filter) __asm__("FUN_08d61360");

private:
    int m_count;
    int m_capacity;
    CTmcStorageBase **m_data;
    int m_growth;
};

class CGTmcSortVector : public CGTmcNavDevCtrl, public CTmcTask, public CTmcReferenceSource {
public:
    CGTmcSortVector(int country, CPTmcConfig *config, CTmcSharedMemory *memory, int priority, int minimumDistance,
                    CTmcTask *parent);
    virtual ~CGTmcSortVector();
    virtual void onReferenceChanged(const CTmcReferencePosition &position) __asm__("FUN_08d61044");
    virtual void onRouteDistanceChanged(int distance) __asm__("FUN_08d60f90");
    virtual void onUpdate(CTmcStorageIdUpdates &updates) __asm__("FUN_08d61198");
    virtual CTmcStorageBase *createStorage(int id, CTmcStorageBase *window) __asm__("FUN_08d613c4");
    virtual void setState(int state) __asm__("FUN_08d60de8");
    virtual void refresh() __asm__("FUN_08d60d8c");
    virtual void forceUpdate();
    virtual void referencePosition(CTmcReferencePosition &position);
    virtual void referenceDistance(int &distance);

private:
    int count() const __asm__("FUN_08d60d6c");
    CTmcStorageBase *find(int id) __asm__("FUN_08d60e40");
    void erase(const int &storageId) __asm__("FUN_08d60ea8");
    int insert(const int &storageId) __asm__("FUN_08d60f14");
    void clear() __asm__("FUN_08d614ec");

    CGTmcFilterVector m_filters;
    CTmcReferencePosition m_lastReference;
    int m_lastRouteDistance;
};

#endif
