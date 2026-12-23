#ifndef CGLOADERREQUESTS_H
#define CGLOADERREQUESTS_H

#pragma interface

#include "CGFileResource.h"
#include "CHeapManagement.h"
#include "CHeapObject.h"
#include "CHeapReference.h"
#include "../isdb/CHeapSingleFileJob.h"

class COrionLoader {
public:
    virtual void load();
};

class CGLoader : public CHeapObject, public COrionLoader {
public:
    enum { Type = 47, MaximumResourceAmount = 16 };

    CGLoader();
    virtual ~CGLoader();
    static bool create(CHeapManagement *heap, CHeapReference &loader);
    void addResource(CGResource *resource, unsigned index) __asm__("FUN_092462a0");
    bool canAddResource(CGResource *resource, unsigned index) __asm__("FUN_09246340");
    unsigned long long getSize() __asm__("FUN_092463fa");
    virtual int startLoadJob(CHeapSingleFileJob *job) __asm__("FUN_09246434");
    virtual void acknowledgeLoadedJob() __asm__("FUN_0924656c");
    virtual int isJobAcknowledged() __asm__("FUN_092465d4");
    virtual int isAvailable();
    virtual void freeLoader() __asm__("FUN_09246678");
    void addLoaderReference() __asm__("FUN_09246648");

    CGResource *m_resources[MaximumResourceAmount];
};

#endif
