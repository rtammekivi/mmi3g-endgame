#ifndef CHBVARIANTBUILDER_H
#define CHBVARIANTBUILDER_H

#pragma interface

#include "CHBVariant.h"

class CHBVariantArrayData;
class CHBVariantRowArray;

CHBVariantArrayData *createVariantArray(int capacity, int increment) __asm__("FUN_08328088");
CHBVariantRowArray *createVariantRowArray(int capacity, int increment) __asm__("FUN_083276b8");

class CHBVariantArrayRef {
public:
    CHBVariantArrayRef &operator=(CHBVariantArrayData *data) __asm__("FUN_083323c8");
    operator const void *() const { return m_data; }

private:
    CHBVariantArrayData *m_data;
};

class CHBVariantRowArrayRef {
public:
    CHBVariantRowArrayRef &operator=(CHBVariantRowArray *data) __asm__("FUN_08332944");
    operator const void *() const { return m_data; }

private:
    CHBVariantRowArray *m_data;
};

class CHBVariantListBuilder {
public:
    CHBVariantListBuilder(int capacity, int increment);
    ~CHBVariantListBuilder();
    int create() __asm__("FUN_083323f8");
    int set(unsigned index, const CHBVariant &value) __asm__("FUN_08332668");
    CHBVariantList list() const __asm__("FUN_08334150");

private:
    void *m_vtable;
    int m_capacity;
    int m_increment;
    CHBVariantArrayRef m_data;
};

class CHBVariantMapBuilder {
public:
    CHBVariantMapBuilder(int capacity, int increment);
    ~CHBVariantMapBuilder();
    int create() __asm__("FUN_08332974");
    int set(unsigned index, const CHBVariantList &row) __asm__("FUN_083329b8");
    CHBVariantMap map() const __asm__("FUN_08333690");

private:
    CHBVariantRowArray *data() const __asm__("FUN_08333678");

    void *m_vtable;
    int m_capacity;
    int m_increment;
    CHBVariantRowArrayRef m_data;
};

#endif
