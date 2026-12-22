#ifndef CGSCENERYCONTAINERPOINTER_H
#define CGSCENERYCONTAINERPOINTER_H

#include "CHBList.h"
#include "CHBTrace.h"

unsigned atomic_sub_value(volatile unsigned *value, unsigned amount) __asm__("FUN_0804aac8");
void atomic_sub(volatile unsigned *value, unsigned amount) __asm__("FUN_0804bb68");
void atomic_add(volatile unsigned *value, unsigned amount) __asm__("FUN_0804992c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char s_CGSceneryData_cpp[] __asm__("s_09830bb0");

struct CGHydraTileId {
    CGHydraTileId() : m_layer(0), m_tile(0) {}

    unsigned m_layer;
    unsigned long long m_tile;
};

class CGSceneryContainerOwner {
public:
    virtual void containerReleased() = 0;
};

class CGSceneryContainerBase {
public:
    void addReference() { atomic_add(&m_references, 1); }
    void release()
    {
        if (!m_references)
            hbAssertFailed(211, s_CGSceneryData_cpp);
        CGSceneryContainerOwner *owner = m_owner;
        if (owner) {
            if (!isStillReferenced())
                owner->containerReleased();
        } else {
            atomic_sub(&m_references, 1);
        }
    }

    unsigned m_references;
    void *m_accessor;
    CGHydraTileId m_id;
    CGSceneryContainerOwner *m_owner;

private:
    int isStillReferenced() { return atomic_sub_value(&m_references, 1) != 1; }
};

class CGSceneryContainer : public CGSceneryContainerBase {
};

class CGSceneryImageContainer : public CGSceneryContainerBase {
};

template <class T> class CGSceneryContainerPointer {
public:
    CGSceneryContainerPointer() : m_container(0) {}
    CGSceneryContainerPointer(const CGSceneryContainerPointer &other) : m_container(other.m_container)
    {
        if (m_container)
            m_container->addReference();
    }
    ~CGSceneryContainerPointer()
    {
        if (m_container)
            m_container->release();
    }
    CGSceneryContainerPointer &operator=(const CGSceneryContainerPointer &other)
    {
        T *container = other.m_container;
        if (m_container != container) {
            if (m_container)
                m_container->release();
            m_container = container;
            if (container)
                container->addReference();
        }
        return *this;
    }

    T *m_container;
};

#endif
