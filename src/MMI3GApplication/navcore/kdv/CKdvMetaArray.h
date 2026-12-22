#ifndef CKDVMETAARRAY_H
#define CKDVMETAARRAY_H

#include "kdvData.h"

enum { SUB_ARRAY_COUNT = 2000, SUB_ARRAY_SIZE = 128, NO_POSITION = -2 };

void clearWayInfo(SKdvWayInfo *info) __asm__("FUN_08ecc264");
void mergeWayInfo(int mode, SKdvWayInfo *info, const SKdvWayInfo *other) __asm__("FUN_08ece3b8");

class CKdvSubArrayPool {
public:
    SKdvSubArray *subArray(unsigned short number) __asm__("FUN_08ecbf88");
    const SKdvSubArray *constSubArray(unsigned short number) const __asm__("FUN_08ed6654");
    unsigned short next(unsigned short number) const __asm__("FUN_08ed669c");
    void setNext(unsigned short number, unsigned short next) __asm__("FUN_08ed66b8");
    unsigned short acquire() __asm__("FUN_08ed679c");
    void release(unsigned short number) __asm__("FUN_08ed6808");
    void releaseAll(unsigned short number) __asm__("FUN_08ed68c8");
    void init() __asm__("FUN_08ed686c");

    SKdvSubArray *m_subArrays;
    unsigned short *m_free;
};

class CKdvMetaArrayPos {
public:
    CKdvMetaArrayPos(CKdvSubArrayPool *pool, SKdvMetaArrayHeader *header, SKdvMetaArrayPos *position);
    ~CKdvMetaArrayPos();
    CKdvMetaArrayPos &operator=(const CKdvMetaArrayPos &other) __asm__("FUN_08ed69c0");
    void load() __asm__("FUN_08ecbfd0");
    int isInFirst() __asm__("FUN_08ed6a70");
    int isBeforeFirst() __asm__("FUN_08ed690c");
    int isAfterLast() __asm__("FUN_08ed694c");
    int isInLast() __asm__("FUN_08ed7090");
    void toStart() __asm__("FUN_08ed6b4c");
    void toEnd() __asm__("FUN_08ed6af0");
    void invalidate() __asm__("FUN_08ed6abc");
    int isLastIndex() __asm__("FUN_08ed6a14");
    void next() __asm__("FUN_08ed6bf8");
    void previous() __asm__("FUN_08ed6d24");
    void nextSubArray() __asm__("FUN_08ed6b9c");
    void previousSubArray() __asm__("FUN_08ed6ccc");
    void stepBack() __asm__("FUN_08ed6d88");
    void moveTo(int position) __asm__("FUN_08ed6de8");
    void skipSubArray() __asm__("FUN_08ed6f0c");
    void skipSubArrayBack() __asm__("FUN_08ed6fa4");
    void split(int *subArray, int *index) __asm__("FUN_08ed7018");
    void readInfo(SKdvWayInfo *info) __asm__("FUN_08ed70d0");

    CKdvSubArrayPool *m_pool;
    SKdvMetaArrayHeader *m_header;
    SKdvMetaArrayPos *m_position;
    SKdvSubArray *m_subArray;
    int m_isReadOnly;

    void advance() __asm__("FUN_08ed6c68");
    unsigned twid() __asm__("FUN_08ecbffc");

    SKdvSubArray *subArray()
    {
        if (!m_subArray)
            load();
        return m_subArray;
    }

    int isFirstSubArray()
    {
        return subArray() && !m_subArray->m_previous;
    }

    int isAtStart()
    {
        return m_position->m_position == -1 && isBeforeFirst();
    }

    int isAtEnd()
    {
        return m_position->m_position == m_header->m_count && isAfterLast();
    }
};

class CKdvMetaArrayIterator {
public:
    CKdvMetaArrayIterator(CKdvSubArrayPool *pool, SKdvMetaArrayHeader *header, int position);
    int operator!=(const CKdvMetaArrayIterator &other) const __asm__("FUN_08ecc12c");
    unsigned operator*() __asm__("FUN_08ecc0b0");
    CKdvMetaArrayIterator &operator++() __asm__("FUN_08ecc048");
    CKdvMetaArrayIterator &operator--() __asm__("FUN_08ecc090");
    CKdvMetaArrayIterator &operator+=(int count) __asm__("FUN_08ecc068");
    int index() const __asm__("FUN_08ecc0c8");

    SKdvMetaArrayPos m_position;
    CKdvMetaArrayPos m_current;
};

class CKdvMetaArray {
public:
    CKdvMetaArray(CKdvSubArrayPool *pool, SKdvMetaArrayHeader *header);
    CKdvMetaArray(CKdvSubArrayPool *pool, const SKdvMetaArrayHeader *header);
    ~CKdvMetaArray();
    void clear() __asm__("FUN_08ed7160");
    int isEmpty() const __asm__("FUN_08ed71ec");
    int add(unsigned twid, const SKdvWayInfo *info) __asm__("FUN_08ed7204");
    void assign(const CKdvMetaArray &other) __asm__("FUN_08ed732c");
    CKdvMetaArrayIterator begin() const __asm__("FUN_08ecc0dc");
    CKdvMetaArrayIterator end() const __asm__("FUN_08ecc104");

    CKdvSubArrayPool *m_pool;
    SKdvMetaArrayHeader *m_header;
    int m_isReadOnly;
};

CKdvSubArrayPool *subArrayPool() __asm__("FUN_08ed6758");

#endif
