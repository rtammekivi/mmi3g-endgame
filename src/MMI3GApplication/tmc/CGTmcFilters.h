#ifndef CGTMCFILTERS_H
#define CGTMCFILTERS_H

#pragma interface

#include "CTmcRejectedEventCodes.h"
#include "CTmcStorage.h"

class CTmcRouteStorage : public CTmcStorageBase {
public:
    CTmcRouteStorage(int indexed, int mode);

private:
    int m_data[13];
};

class CTmcRadiusStorage : public CTmcStorageBase {
public:
    CTmcRadiusStorage(int indexed, int mode);

private:
    int m_data[13];
};

class CTmcAreaStorage : public CTmcStorageBase {
public:
    CTmcAreaStorage(int indexed, int mode);

private:
    int m_data[13];
};

class CTmcSharedMemory;

class CGTmcFilter : public CTmcStorageBase {
public:
    virtual int insert(const int &storageId, int context) __asm__("FUN_080f9da0");
    virtual void items(int first, int count, CTmcEntryList &result, int context) __asm__("FUN_080f9f10");
    virtual int retainAll(CTmcIdList &storageIds) __asm__("FUN_080fa38c");
    virtual int eraseId(const int &storageId) __asm__("FUN_080f9ff8");
    virtual int storageIdAt(int position) __asm__("FUN_080fa0e0");
    virtual bool erase(int position) __asm__("FUN_080fa1c4");
    virtual int update(int context) __asm__("FUN_080f9e7c");
    virtual int stateAt(int position) __asm__("FUN_080fa150");
    virtual int v21();
    virtual int v22();
    virtual int v23();
    virtual int v24();
    virtual int matches(const int &storageId);
    virtual CHBString describe(const int &storageId);

protected:
    CTmcStorageBase *m_accepted;
    CTmcStorageBase *m_refused;
    CTmcSharedMemory *m_memory;
    int m_position;
};

class CGTmcRouteFilter : public CGTmcFilter {
public:
    CGTmcRouteFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
    virtual CHBString describe(const int &storageId) __asm__("FUN_080f9a84");
};

class CGTmcSdarsNoFreeFlowingFilter : public CGTmcFilter {
public:
    CGTmcSdarsNoFreeFlowingFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
};

class CGTmcIsAreaFilter : public CGTmcFilter {
public:
    CGTmcIsAreaFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
};

class CGTmcHasCoordFilter : public CGTmcFilter {
public:
    CGTmcHasCoordFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
    virtual int matches(const int &storageId) __asm__("FUN_080f9b50");
    virtual CHBString describe(const int &storageId) __asm__("FUN_080f9bc0");
};

class CGTmcSdarsIncidentFilter : public CGTmcFilter {
public:
    CGTmcSdarsIncidentFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
};

class CGTmcIsExtremeUrgentFilter : public CGTmcFilter {
public:
    CGTmcIsExtremeUrgentFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
};

class CGTmc50kmRadiusFilter : public CGTmcFilter {
public:
    CGTmc50kmRadiusFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);

private:
    int m_region[5];
};

class CGTmcClassFilter : public CGTmcFilter {
public:
    CGTmcClassFilter(int roadClass, CTmcStorageBase *accepted, CTmcStorageBase *refused);

private:
    int m_roadClass;
};

class CGTmcCountryFilter : public CGTmcFilter {
public:
    CGTmcCountryFilter(int country, CTmcStorageBase *accepted, CTmcStorageBase *refused);

private:
    int m_country;
};

class CGTmcRejectedEventCodeFilter : public CGTmcFilter {
public:
    CGTmcRejectedEventCodeFilter(CTmcEventCodeList *codes, int rejected, CTmcStorageBase *accepted, CTmcStorageBase *refused);

private:
    CTmcEventCodeList m_codes;
    int m_rejected;
};

#endif
