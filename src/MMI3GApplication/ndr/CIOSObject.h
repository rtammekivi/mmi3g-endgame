#ifndef CIOSOBJECT_H
#define CIOSOBJECT_H

#pragma interface

#include "CValue.h"

class CIOSObject;

struct CIOSListEntry {
    CIOSListEntry(int entryKey, int entryArgument, CIOSObject *entryObject)
        : key(entryKey), argument(entryArgument), object(entryObject)
    {
    }

    int key;
    int argument;
    CIOSObject *object;
};

class TList2 {
public:
    TList2(CIOSObject *invalid, const int &initial, const int &growth) __asm__("FUN_08f59548");
    virtual ~TList2();
    virtual int add(int key, CIOSObject *object, int argument) __asm__("FUN_08f593f4");
    virtual int removeAll(CIOSObject *object, int argument) __asm__("FUN_08f58cc8");
    virtual int remove(int key, CIOSObject *object, int argument) __asm__("FUN_08f59718");
    virtual int removeChecked(int index) __asm__("FUN_08f58dbe");
    virtual int replace(CIOSObject *object, int argument) __asm__("FUN_08f5974e");
    virtual int replace(int key, CIOSObject *object, int argument) __asm__("FUN_08f5979c");
    virtual int findKey(int key) __asm__("FUN_08f597dc");
    virtual int find(CIOSObject *object) __asm__("FUN_08f58d84");
    virtual CIOSObject *objectOfKey(int key) __asm__("FUN_08f59812");
    virtual CIOSObject *objectAt(int index) __asm__("FUN_08f58e90");
    virtual int keyAt(int index) __asm__("FUN_08f59852");
    virtual int argumentAt(int index) __asm__("FUN_08f58ebe");
    virtual int count() __asm__("FUN_08f58e80");
    virtual void clear() __asm__("FUN_08f591c8");
    virtual int find(int key, CIOSObject *object, int argument) __asm__("FUN_08f59334");
    virtual void removeAt(int index) __asm__("FUN_08f595f4");
    virtual void setObjectAt(int index, CIOSObject *object) __asm__("FUN_08f59880");

    void init(const int &initial, const int &growth) __asm__("FUN_08f59528");
    int grow(const int &count) __asm__("FUN_08f59380");
    int freeIndex() __asm__("FUN_08f591b0");

    CIOSObject *m_invalid;
    int m_count;
    int m_capacity;
    int m_growth;
    CIOSListEntry *m_entries;
    int m_24;
};

struct CIOSClassName {
    const char *m_name;
};

class CIOSObject {
public:
    CIOSObject(int id, const char *name, const char *unit, const char *description);
    virtual ~CIOSObject();
    virtual CValue &name() __asm__("FUN_08f59004");
    virtual CValue &description() __asm__("FUN_08f589c2");
    virtual CValue &unit() __asm__("FUN_08f59016");
    virtual int update(const CValue &value, int id) __asm__("FUN_08f590e4");
    virtual void invalidate() __asm__("FUN_08f59144");
    virtual int updateInternal(const CValue &value, int id) __asm__("FUN_08f590cc");
    virtual CValue &value(int id) __asm__("FUN_08f58c60");
    virtual int setMode(unsigned mode) __asm__("FUN_08f5904c");
    virtual int mode() __asm__("FUN_08f575d0");
    virtual int id() __asm__("FUN_08f58e38");
    virtual void notifyListeners() __asm__("FUN_08f58eec");
    virtual void notifyListeners(CIOSObject *source, int argument) __asm__("FUN_08f58f68");
    virtual int addListener(CIOSObject *listener, int argument) __asm__("FUN_08f59490");
    virtual int acceptListener(CIOSObject *object) __asm__("FUN_08f58cb8");
    virtual void removeListener(CIOSObject *listener, int argument) __asm__("FUN_08f58d6c");
    virtual void removeListener(CIOSObject *listener) __asm__("FUN_08f58df4");
    virtual void onTimer(int *timer) __asm__("FUN_08f58e64");
    virtual int set(const CValue &value) __asm__("FUN_08f590fc");
    virtual CValue &get() __asm__("FUN_08f589b0");
    virtual CValue &changedValue(int id) __asm__("FUN_08f59028");
    virtual void setChanged() __asm__("FUN_08f59118");
    virtual int isA(const void *type) __asm__("FUN_08f5912c");
    virtual void lock(int id) __asm__("FUN_08f59188");
    virtual void unlock() __asm__("FUN_08f5916c");
    virtual CIOSObject *cast(const CIOSClassName *name) __asm__("FUN_08f58c9c");
    virtual const char *className() __asm__("FUN_08f58c74");
    virtual int reconstruct(const CValue &value) __asm__("FUN_08f575e2");
    virtual void notify(CIOSObject *source, int argument) __asm__("FUN_08f58e48");

    int assign(const CValue &value, int mode) __asm__("FUN_08f5906c");

    TList2 m_listeners;
    int m_id;
    CValue m_name;
    CValue m_unit;
    CValue m_description;
    CValue m_value;
    int m_mode;
    int m_changed;
};

class CIOSErrorObject : public CIOSObject {
public:
    CIOSErrorObject();
    virtual ~CIOSErrorObject();
    virtual int update(const CValue &value, int id) __asm__("FUN_08f58ad4");
    virtual CValue &value(int id) __asm__("FUN_08f58af4");
    virtual CValue &changedValue(int id) __asm__("FUN_08f58b1c");
    virtual CIOSObject *cast(const CIOSClassName *name) __asm__("FUN_08f589fc");
    virtual const char *className() __asm__("FUN_08f589d4");
    virtual CValue &data() __asm__("FUN_08f58b60");
    virtual void setData(const CValue &value) __asm__("FUN_08f58b48");
    virtual int rebuild() __asm__("FUN_08f58b74");

private:
    CValue m_data;
};

#endif
