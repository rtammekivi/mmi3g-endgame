#ifndef CGSCENERYCONTAINERPOINTER_H
#define CGSCENERYCONTAINERPOINTER_H

#pragma interface

#include "CHBList.h"
#include "CHBTrace.h"

unsigned atomic_sub_value(volatile unsigned *value, unsigned amount) __asm__("FUN_0804aac8");
void atomic_sub(volatile unsigned *value, unsigned amount) __asm__("FUN_0804bb68");
void atomic_add(volatile unsigned *value, unsigned amount) __asm__("FUN_0804992c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

#ifndef CGSCENERY_FILE
#define CGSCENERY_FILE "s_09830bb0"
#endif

extern const char s_CGSceneryData_cpp[] __asm__(CGSCENERY_FILE);

#ifndef CGSCENERYCONTAINER_FILE
#define CGSCENERYCONTAINER_FILE s_CGSceneryData_cpp
#endif

struct CGHydraTileId {
    CGHydraTileId() : m_layer(0), m_tile(0) {}
    CGHydraTileId(const unsigned &layer, const unsigned long long &tile) : m_layer(layer), m_tile(tile) {}
    bool operator==(const CGHydraTileId &other) const { return m_layer == other.m_layer && m_tile == other.m_tile; }
    int operator>(const CGHydraTileId &other) const
    {
        return m_layer > other.m_layer || (m_layer == other.m_layer && m_tile > other.m_tile);
    }

    unsigned m_layer;
    unsigned long long m_tile;
};

class CGSceneryContainerOwner {
public:
    virtual void containerReleased() = 0;
};

class CGSceneryContainerBase {
public:
    CGSceneryContainerBase(const CGHydraTileId &id) : m_references(0), m_accessor(0), m_id(id), m_owner(0) {}
    CGSceneryContainerBase(const CGHydraTileId &id, void *accessor, CGSceneryContainerOwner *owner)
        : m_references(0), m_accessor(accessor), m_id(id), m_owner(owner)
    {
    }
    ~CGSceneryContainerBase()
    {
        if (m_references)
            hbAssertFailed(191, CGSCENERYCONTAINER_FILE);
        if (m_accessor)
            hbAssertFailed(193, CGSCENERYCONTAINER_FILE);
    }
    const CGHydraTileId &id() const { return m_id; }
    unsigned references() const { return m_references; }
    void *exchangeAccessor(void *accessor)
    {
        if (m_references)
            hbAssertFailed(254, CGSCENERYCONTAINER_FILE);
        void *previous = m_accessor;
        m_accessor = accessor;
        return previous;
    }
    void addReference() { atomic_add(&m_references, 1); }
    void release()
    {
        if (!m_references)
            hbAssertFailed(211, CGSCENERYCONTAINER_FILE);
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
public:
    CGSceneryContainer(const CGHydraTileId &id) : CGSceneryContainerBase(id) {}
    CGSceneryContainer(const CGHydraTileId &id, void *accessor, CGSceneryContainerOwner *owner)
        : CGSceneryContainerBase(id, accessor, owner)
    {
    }
};

class CGSceneryImageContainer : public CGSceneryContainerBase {
public:
    CGSceneryImageContainer(const CGHydraTileId &id) : CGSceneryContainerBase(id) {}
    CGSceneryImageContainer(const CGHydraTileId &id, void *accessor, CGSceneryContainerOwner *owner)
        : CGSceneryContainerBase(id, accessor, owner)
    {
    }
};

template <class T> class CGSceneryContainerPointer {
public:
    CGSceneryContainerPointer() : m_container(0) {}
    explicit CGSceneryContainerPointer(T *container) : m_container(container)
    {
        if (m_container)
            m_container->addReference();
    }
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
