#ifndef CGFILERESOURCE_H
#define CGFILERESOURCE_H

#pragma interface

#include "CHBString.h"
#include "CGnTrace.h"

class CGFileResourceAdministrator;
class CGFileResourceTask;

class CHBMutexPair {
public:
    CHBMutexPair(int recursive, int shared);
    ~CHBMutexPair();

    int m_count;
    unsigned m_owner;
};

int lockMutex(CHBMutexPair *mutex) __asm__("FUN_0804c770");
int unlockMutex(CHBMutexPair *mutex) __asm__("FUN_0804bd28");

struct CGFileResourceDescription {
    char m_type;
    CHBString m_name;
    unsigned long long m_size;
    CHBString m_fileName;
    long long m_offset;
};

class CGResource {
public:
    CGResource(const CHBString &name, unsigned long long size);
    virtual ~CGResource();
    virtual bool read(long long offset, unsigned length, void *buffer) = 0;
    virtual bool read(int jobIdentifier, long long offset, unsigned length, void *buffer) = 0;

    CHBString m_name;
    unsigned long long m_size;
    char m_header[256];
};

struct CGFileResourceState {
    enum { Created = 0, Opening = 1, Ready = 2, Checking = 3, ClosePending = 4, Closing = 5, Destroyed = 6 };
};

class CGFileResource : public CGResource {
public:
    CGFileResource(CGFileResourceAdministrator *administrator, const CHBString &name, unsigned long long size,
                   const CHBString &fileName, long long offset);
    virtual ~CGFileResource();
    virtual bool read(long long offset, unsigned length, void *buffer) __asm__("FUN_080b2c04");
    virtual bool read(int jobIdentifier, long long offset, unsigned length, void *buffer) __asm__("FUN_080b2b98");
    virtual void destroy() __asm__("FUN_080b2464");

    static bool create(CGFileResourceAdministrator *administrator, const CGFileResourceDescription &description,
                       CGFileResource *&resource) __asm__("FUN_080b2348");
    bool open() __asm__("FUN_080b24c8");
    void check() __asm__("FUN_080b2650");
    void pending() __asm__("FUN_080b27b8");
    bool read(long long offset, unsigned length, void *buffer, int noCheck) __asm__("FUN_080b28ec");
    bool executeOpen(CGFileResourceTask *task) __asm__("FUN_080b2c30");
    void completeOpen(CGFileResourceTask *task) __asm__("FUN_080b2e30");
    bool executeCheck(CGFileResourceTask *task) __asm__("FUN_080b2e38");
    void completeCheck(CGFileResourceTask *task) __asm__("FUN_080b3144");
    bool executeClose(CGFileResourceTask *task) __asm__("FUN_080b314c");
    void completeClose(CGFileResourceTask *task) __asm__("FUN_080b31c8");
    bool matches(const CGFileResourceDescription &description) __asm__("FUN_080b3278");

    bool isReady() const { return m_state == CGFileResourceState::Ready; }

    CGFileResourceAdministrator *m_administrator;
    CHBString m_fileName;
    long long m_offset;
    CHBMutexPair m_mutex;
    int m_handle;
    int m_busy;
    unsigned char m_state;
};

#endif
