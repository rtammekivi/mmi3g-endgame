#ifndef CMOSTFBLOCKREGISTRY_H
#define CMOSTFBLOCKREGISTRY_H

#pragma interface

#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CMostFblock {
public:
    void addDevice(void *device) __asm__("FUN_0808fb60");
};

class CMostFblockRegistry {
public:
    CMostFblock *find(unsigned address) __asm__("FUN_08068f70");
    void add(unsigned address, CMostFblock *fblock) __asm__("FUN_080692e8");
};

CMostFblockRegistry *fblockRegistry() __asm__("FUN_08182a58");
void lockRegistry() __asm__("FUN_08182a78");
void *mostControlClient() __asm__("FUN_08182aa8");
int registryLock() __asm__("FUN_0807543c");
int mostConfiguration() __asm__("FUN_0804d424");
int configuredFblockId(int configuration, int fblockId) __asm__("FUN_08074c60");

class CMostRegistryLock {
public:
    CMostRegistryLock() : m_lock(registryLock()) { lockRegistry(); }
    ~CMostRegistryLock();

private:
    int m_lock;
};

#endif
