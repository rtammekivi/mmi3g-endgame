#ifndef NDR_CVALUEQUEUE_H
#define NDR_CVALUEQUEUE_H

#pragma interface

#include "CIOSObject.h"
#include "TList.h"

class CValueQueue : public CIOSObject {
public:
    CValueQueue(int id, const char *name, const char *b, int size);
    virtual ~CValueQueue();
    int empty(int handle) __asm__("FUN_0808732c");
    void deleteReadHandle(unsigned handle) __asm__("FUN_0808734c");
    int size(int handle) __asm__("FUN_08087394");
    int calcQueueSize(int handle) __asm__("FUN_080873bc");
    void lock() __asm__("FUN_08087a2c");
    void unlock() __asm__("FUN_08087a48");
    int createReadHandle() __asm__("FUN_0808742c");
    CIOSObject *readValue(int handle) __asm__("FUN_0808750c");
    int advance() __asm__("FUN_08087540");
    int put(const void *buf, unsigned n) __asm__("FUN_080877e4");
    int write(const void *buf, unsigned n) __asm__("FUN_0808782c");
    int read(int handle, void **buf) __asm__("FUN_0808791c");

    TList<CIOSObject *> mValues;
    int mHandles;
    int mSize;
    int mRead[10];
    int mWrite;
    int mPos[10];
    CMutex mMutex;
    int mF8[21];
    int m14c[21];
};

#endif
