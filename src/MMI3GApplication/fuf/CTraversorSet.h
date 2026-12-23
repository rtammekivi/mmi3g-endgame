#ifndef CTRAVERSORSET_H
#define CTRAVERSORSET_H

#pragma interface

class CTraversorId {
public:
    ~CTraversorId();
};

class CTraversorList {
public:
    ~CTraversorList();
    int count() const { return m_count; }
    CTraversorId *&operator[](int index) __asm__("FUN_08e64880");

private:
    int m_count;
    int m_4[4];
};

class CTraversorKey {
public:
    virtual ~CTraversorKey();
    virtual void slot2();
    virtual void slot3();

private:
    int m_4;
};

class CTraversorValue {
public:
    virtual ~CTraversorValue();
};

class CTraversorBase : public CTraversorKey, public CTraversorValue {
public:
    virtual ~CTraversorBase();

private:
    int m_12[4];
};

class CTraversorSet : public CTraversorBase {
public:
    virtual ~CTraversorSet();

private:
    CTraversorList m_ids;
};

#endif
