#ifndef CGACCESSORMAP_H
#define CGACCESSORMAP_H

#pragma interface

#include "CHBList.h"

class CHBSemaphore {
public:
    int wait(int timeout) __asm__("FUN_080804bc");
    void signal() __asm__("FUN_08080678");

private:
    int m_0[8];
};

struct CGSoarAttribute {
    int m_offset;
    int m_0[4];
    int m_format;
    int m_table;
};

struct CGSoarContainer {
    int m_0[142];
    int m_offsets;
    int m_572;
    CGSoarAttribute m_heights;
    CGSoarAttribute m_errors;
};

class CGSoarAccessor {
public:
    virtual ~CGSoarAccessor();
    unsigned long long getBaseIndex() const { return m_baseIndex; }
    unsigned int getScale() const { return m_scale; }
    unsigned long long getIndex() const { return m_index; }
    const CGSoarContainer *getContainer() const { return m_container; }

private:
    int m_4;
    const CGSoarContainer *m_container;
    unsigned long long m_baseIndex;
    unsigned int m_scale;
    unsigned long long m_index;
};

struct CGLoadedAccessor {
    CGSoarAccessor *m_accessor;
    unsigned int m_lastTouchedTime;
};

enum CGAccessorState {
    ACCESSOR_OPEN,
    ACCESSOR_PREFETCH,
    ACCESSOR_LOADING,
    ACCESSOR_LOADED,
    ACCESSOR_FAILED
};

struct CGAccessorRequest {
    CGAccessorRequest();
    CGAccessorRequest(unsigned long long index, int state) __asm__("FUN_09355d6c");
    bool operator==(const CGAccessorRequest &other) const __asm__("FUN_09355d84");

    unsigned long long m_index;
    int m_state;
    CGSoarAccessor *m_accessor;
};

struct CGAccessorRequestList : CHBList<CGAccessorRequest> {
    int lastIndexOf(const CGAccessorRequest &request) const __asm__("FUN_09355de4");
};

class CGAccessorMap;

class CGAccessorMapEvent {
public:
    CGAccessorMapEvent(CGAccessorMap *map, int type, int priority, CGSoarAccessor *accessor);
    void send() __asm__("FUN_09356e4c");

private:
    CGAccessorMap *m_map;
    int m_priority;
    int m_type;
    CGSoarAccessor *m_accessor;
};

class CGAccessorMap {
public:
    CGAccessorMap();
    virtual ~CGAccessorMap();

    int getAccessorToLoad(unsigned long long &index) __asm__("FUN_0935609c");
    void accessorLoadingFailed() __asm__("FUN_09356208");
    void accessorLoaded(CGSoarAccessor *accessor) __asm__("FUN_09356310");
    unsigned int getNumberOfLoadedContainers() __asm__("FUN_0935640c");
    int find(const unsigned long long &index, CGLoadedAccessor &result) __asm__("FUN_093564bc");
    CGLoadedAccessor popLastUsedContainer() __asm__("FUN_09356628");
    void addAccessor(CGSoarAccessor *accessor) __asm__("FUN_09356b74");
    void releaseUnused() __asm__("FUN_09356ec0");
    int update() __asm__("FUN_09356f10");
    void requestContainer(const unsigned long long &index) __asm__("FUN_09357020");

private:
    void release(CGSoarAccessor *accessor) __asm__("FUN_09356e88");

    CHBSemaphore m_semaphore;
    unsigned int m_time;
    CHBList<CHBList<CGLoadedAccessor> > m_buckets;
    CGAccessorRequestList m_requests;
    int m_isLoading;
    CHBSemaphore m_idle;
    int m_isIdleTaken;
    int m_requestState;
};

#endif
