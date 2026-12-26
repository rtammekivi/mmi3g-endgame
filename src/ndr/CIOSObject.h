#ifndef NDR_CIOSOBJECT_H
#define NDR_CIOSOBJECT_H

#pragma interface

#include "CValue.h"

class CIOSObject;

struct TListEntry {
    TListEntry(int k, int a, CIOSObject *o) : key(k), arg(a), obj(o) {}

    int key;
    int arg;
    CIOSObject *obj;
};

class TList2 {
public:
    TList2(CIOSObject *invalid, const int &initial, const int &grow) __asm__("FUN_08045358");
    virtual ~TList2();
    virtual int add(int key, CIOSObject *obj, int arg) __asm__("FUN_08045204");
    virtual int remove(CIOSObject *obj, int arg) __asm__("FUN_08044ad8");
    virtual int remove(int key, CIOSObject *obj, int arg) __asm__("FUN_08045528");
    virtual int removeChecked(int i) __asm__("FUN_08044bce");
    virtual int replace(CIOSObject *obj, int arg) __asm__("FUN_0804555e");
    virtual int replace(int key, CIOSObject *obj, int arg) __asm__("FUN_080455ac");
    virtual int findKey(int key) __asm__("FUN_080455ec");
    virtual int find(CIOSObject *obj) __asm__("FUN_08044b94");
    virtual CIOSObject *objOfKey(int key) __asm__("FUN_08045622");
    virtual CIOSObject *objAt(int i) __asm__("FUN_08044ca0");
    virtual int keyAt(int i) __asm__("FUN_08045662");
    virtual int argAt(int i) __asm__("FUN_08044cce");
    virtual int count() __asm__("FUN_08044c90");
    virtual void clear() __asm__("FUN_08044fd8");
    virtual int find(int key, CIOSObject *obj, int arg) __asm__("FUN_08045144");
    virtual void removeAt(int i) __asm__("FUN_08045404");
    virtual void setArg(int i, int arg) __asm__("FUN_08045690");

    void init(const int &initial, const int &grow) __asm__("FUN_08045338");
    int grow(const int &by) __asm__("FUN_08045190");
    int freeIndex() __asm__("FUN_08044fc0");

    CIOSObject *mInvalid;
    int mCount;
    int mCapacity;
    int mGrowBy;
    TListEntry *mData;
    int m24;
};

class CClassInfo {
public:
    CClassInfo(const char *name) __asm__("FUN_080467e8");
    ~CClassInfo() __asm__("FUN_080467f8");
    const char *mName;
};

void classInfoInit(CClassInfo *info, const char *name) __asm__("FUN_080467e8");
void classInfoExit(CClassInfo *info) __asm__("FUN_080467f8");
extern int typeCount __asm__("d_080994c8");

inline int newType()
{
    int t = typeCount;
    typeCount = t + 1;
    return t;
}

class CMutex {
public:
    void lock() __asm__("FUN_08082188");
    void unlock() __asm__("FUN_08082290");
    CMutex(const char *name);
    virtual ~CMutex();
    void lock(int id) __asm__("FUN_08082188");
    CMutex(int type);
    void init() __asm__("FUN_080822e8");
    int timedLock(void *m, int id, int thread) __asm__("FUN_080820b4");

    int mMutex[2];
    int mOwner;
    const char *mName;
};

class CIOSObject {
public:
    CIOSObject(int id, const char *name, const char *b, const char *c);
    virtual ~CIOSObject();
    virtual CValue &name() __asm__("FUN_08044e14");
    virtual CValue &v68() __asm__("FUN_08044a70");
    virtual CValue &v52() __asm__("FUN_08044e26");
    virtual int update(const CValue &v, int id) __asm__("FUN_08044ef4");
    virtual void invalidate() __asm__("FUN_08044f54");
    virtual int update2(const CValue &v, int id) __asm__("FUN_08044edc");
    virtual CValue &value(int id) __asm__("FUN_08044a4c");
    virtual int setMode(unsigned mode) __asm__("FUN_08044e5c");
    virtual int mode() { return mMode; }
    virtual int id() __asm__("FUN_08044c48");
    virtual void notifyListeners() __asm__("FUN_08044cfc");
    virtual void notifyListeners(CIOSObject *src, int arg) __asm__("FUN_08044d78");
    virtual int addListener(CIOSObject *l, int arg) __asm__("FUN_080452a0");
    virtual int acceptListener(CIOSObject *o) __asm__("FUN_08044ac8");
    virtual void removeListener(CIOSObject *l, int arg) __asm__("FUN_08044b7c");
    virtual void removeListener(CIOSObject *l) __asm__("FUN_08044c04");
    virtual void onTimer(int *t) __asm__("FUN_08044c74");
    virtual int set(const CValue &v) __asm__("FUN_08044f0c");
    virtual CValue &get() __asm__("FUN_08044a5e");
    virtual CValue &getChangedValue(int id) __asm__("FUN_08044e38");
    virtual void changed() __asm__("FUN_08044f28");
    virtual int isA(const void *type) __asm__("FUN_08044f3c");
    virtual void lock(int who) __asm__("FUN_08044f98");
    virtual void unlock() __asm__("FUN_08044f7c");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08044aac");
    virtual const char *className() __asm__("FUN_08044a84");
    virtual int reconstruct(const CValue &v) { return 1; }
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08044c58");

    int setIn(const CValue &v, int mode) __asm__("FUN_08044e7c");

    TList2 mListeners;
    int mId;
    CValue mName;
    CValue m52;
    CValue m68;
    CValue mValue;
    int mMode;
    int mChanged;
};



class CIOSErrorObject : public CIOSObject {
public:
    CIOSErrorObject();
    virtual ~CIOSErrorObject();
    virtual int update(const CValue &v, int id) __asm__("FUN_080457fc");
    virtual CValue &value(int id) __asm__("FUN_0804581c");
    virtual CValue &getChangedValue(int id) __asm__("FUN_08045844");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08045724");
    virtual const char *className() __asm__("FUN_080456fc");
    virtual CValue &data() __asm__("FUN_08045888");
    virtual void setData(const CValue &v) __asm__("FUN_08045870");
    virtual int rebuild() __asm__("FUN_0804589c");

    CValue mData;
};

#endif
