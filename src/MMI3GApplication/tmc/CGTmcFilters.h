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
    virtual int matches(const int &storageId) __asm__("FUN_08d63c50");
    virtual CHBString describe(const int &storageId) __asm__("FUN_08d63cac");
};

class CGTmcIsAreaFilter : public CGTmcFilter {
public:
    CGTmcIsAreaFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
    virtual CHBString describe(const int &storageId) __asm__("FUN_08d64288");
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
    virtual CHBString describe(const int &storageId) __asm__("FUN_08d63dcc");
};

class CGTmcIsExtremeUrgentFilter : public CGTmcFilter {
public:
    CGTmcIsExtremeUrgentFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
    virtual CHBString describe(const int &storageId) __asm__("FUN_08d64190");
};

struct STmcRadiusEntry {
    STmcRadiusEntry() {}
    STmcRadiusEntry(int storageId) : m_storageId(storageId), m_isInside(0) {}

    int m_storageId;
    int m_isInside;
};

class CTmcRadiusEntryList {
public:
    int count() const { return m_count; }
    STmcRadiusEntry &operator[](int index) __asm__("FUN_08d64604");
    const STmcRadiusEntry &operator[](int index) const __asm__("FUN_08d64728");
    void append(const STmcRadiusEntry &entry) __asm__("FUN_08d64a8c");
    void remove(int first, int last) __asm__("FUN_08d64824");

private:
    int m_count;
    int m_capacity;
    STmcRadiusEntry *m_data;
    STmcRadiusEntry m_default;
};

class CGTmc50kmRadiusFilter : public CGTmcFilter {
public:
    CGTmc50kmRadiusFilter(CTmcStorageBase *accepted, CTmcStorageBase *refused);
    virtual int insert(const int &storageId, int context) __asm__("FUN_08d64aa8");
    virtual int eraseId(const int &storageId) __asm__("FUN_08d64890");
    virtual int update(int context) __asm__("FUN_08d6463c");
    virtual int matches(const int &storageId) __asm__("FUN_08d64810");
    virtual CHBString describe(const int &storageId) __asm__("FUN_08d647c8");
    int isInside(const int &storageId) const __asm__("FUN_08d64760");

private:
    CTmcRadiusEntryList m_entries;
};

class CGTmcClassFilter : public CGTmcFilter {
public:
    CGTmcClassFilter(int roadClass, CTmcStorageBase *accepted, CTmcStorageBase *refused);
    virtual int matches(const int &storageId) __asm__("FUN_08d64458");
    virtual CHBString describe(const int &storageId) __asm__("FUN_08d644b0");

private:
    int m_roadClass;
};

class CGTmcCountryFilter : public CGTmcFilter {
public:
    CGTmcCountryFilter(int country, CTmcStorageBase *accepted, CTmcStorageBase *refused);
    virtual CHBString describe(const int &storageId) __asm__("FUN_08d64390");

private:
    int m_country;
};

class CGTmcRejectedEventCodeFilter : public CGTmcFilter {
public:
    CGTmcRejectedEventCodeFilter(CTmcEventCodeList *codes, int rejected, CTmcStorageBase *accepted, CTmcStorageBase *refused);
    virtual int matches(const int &storageId) __asm__("FUN_08d63e28");
    virtual CHBString describe(const int &storageId) __asm__("FUN_08d63e40");
    virtual int hasOtherCode(const int &storageId) __asm__("FUN_08d63f5c");

private:
    CTmcEventCodeList m_codes;
    int m_rejected;
};

#endif
