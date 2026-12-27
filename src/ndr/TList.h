#ifndef NDR_TLIST_H
#define NDR_TLIST_H

#include <stdlib.h>
#include <string.h>
#include "CTrace.h"

template <class T> struct TListEntry1 {
    TListEntry1(int k, T o) : key(k), obj(o) {}
    TListEntry1(const TListEntry1 &e) : key(e.key), obj(e.obj) {}

    int key;
    T obj;
};

template <class T> class TList {
public:
    typedef TListEntry1<T> Entry;

    TList(T invalid, const int &initial, const int &grow);
    virtual ~TList();
    virtual int add(int key, T obj);
    virtual int removeObj(T obj);
    virtual int remove(int key, T obj);
    virtual int replace(T obj, T val);
    virtual int replace(int key, T obj, T val);
    virtual int findKey(int key);
    virtual int findObj(T obj);
    virtual T objOfKey(int key);
    virtual T objAt(int i);
    virtual int keyAt(int i);
    virtual int count();
    virtual void clear();
    virtual int find(int key, T obj);
    virtual void removeAt(int i);
    virtual void setObj(int i, T obj);

    void init(const int &initial, const int &grow);
    int grow(const int &by);
    int freeIndex();

    T mInvalid;
    int mCount;
    int mCapacity;
    int mGrowBy;
    Entry *mData;
    int m24;
};

template <class T> TList<T>::TList(T invalid, const int &initial, const int &grow)
{
    mInvalid = invalid;
    init(initial, grow);
}

template <class T> TList<T>::~TList()
{
    clear();
}

template <class T> int TList<T>::count()
{
    return mCount;
}

template <class T> int TList<T>::freeIndex()
{
    return mCount < mCapacity ? mCount : -2;
}

template <class T> int TList<T>::add(int key, T obj)
{
    if (find(key, obj) != -4)
        return -5;
    int i = freeIndex();
    if (i == -2) {
        i = grow(mGrowBy);
        if (i < 0)
            return -1;
    }
    Entry e(key, obj);
    memcpy(&mData[i], &e, sizeof(e));
    mCount++;
    return i;
}

template <class T> int TList<T>::removeObj(T obj)
{
    int i = 0;
    int n = 0;
    for (i = 0; i < mCapacity; i++) {
        if (mData[i].key == -3)
            break;
        if (mData[i].obj == obj) {
            removeAt(i);
            n++;
        }
    }
    return n;
}

template <class T> int TList<T>::remove(int key, T obj)
{
    int i = find(key, obj);
    if (i == -4)
        return -4;
    removeAt(i);
    return i;
}

template <class T> int TList<T>::replace(T obj, T val)
{
    int i;
    for (i = 0; i < mCapacity; i++) {
        if (mData[i].key == -3)
            break;
        if (mData[i].obj == obj) {
            setObj(i, val);
            return i;
        }
    }
    return -4;
}

template <class T> int TList<T>::replace(int key, T obj, T val)
{
    int i = find(key, obj);
    if (i == -4)
        return -4;
    setObj(i, val);
    return i;
}

template <class T> int TList<T>::findKey(int key)
{
    int i;
    for (i = 0; i < mCapacity; i++) {
        if (mData[i].key == -3)
            break;
        if (mData[i].key == key)
            return i;
    }
    return -4;
}

template <class T> int TList<T>::findObj(T obj)
{
    int i;
    for (i = 0; i < mCapacity; i++) {
        if (mData[i].key == -3)
            break;
        if (mData[i].obj == obj)
            return i;
    }
    return -4;
}

template <class T> T TList<T>::objOfKey(int key)
{
    if (key < 0)
        return mInvalid;
    for (int i = 0; i < mCapacity; i++) {
        Entry &e = mData[i];
        if (e.key == key)
            return e.obj;
    }
    return mInvalid;
}

template <class T> T TList<T>::objAt(int i)
{
    if (i < 0 || i >= mCount)
        return mInvalid;
    return mData[i].obj;
}

template <class T> int TList<T>::keyAt(int i)
{
    if (i < 0 || i >= mCount)
        return -3;
    return mData[i].key;
}

template <class T> void TList<T>::clear()
{
    if (mData != 0) {
        free(mData);
        mData = 0;
    }
    mCount = 0;
    mCapacity = 0;
}

template <class T> int TList<T>::find(int key, T obj)
{
    int i;
    for (i = 0; i < mCapacity; i++) {
        if (mData[i].key == -3)
            break;
        if (mData[i].key == key && mData[i].obj == obj)
            return i;
    }
    return -4;
}

template <class T> void TList<T>::removeAt(int i)
{
    if (i < mCount - 1) {
        Entry e(mData[mCount - 1]);
        memcpy(&mData[i], &e, sizeof(e));
        mData[mCount - 1].key = -3;
        mCount--;
    } else {
        mData[i].key = -3;
        mCount--;
    }
}

template <class T> void TList<T>::setObj(int i, T obj)
{
    Entry e(mData[i].key, obj);
    memcpy(&mData[i], &e, sizeof(e));
}

template <class T> void TList<T>::init(const int &initial, const int &grow)
{
    mGrowBy = grow;
    mCapacity = 0;
    mCount = 0;
    mData = 0;
    this->grow(initial);
}

template <class T> int TList<T>::grow(const int &by)
{
    int n = mCapacity + by;
    Entry *p = (Entry *)realloc(mData, n * sizeof(Entry));
    if (p == 0) {
        debugCrit("Ndr::TList::grow - realloc returned NULL\n");
        return -1;
    }
    mData = p;
    for (int i = mCapacity; i < n; i++)
        mData[i].key = -3;
    int old = mCapacity;
    mCapacity = n;
    return old;
}

#endif
