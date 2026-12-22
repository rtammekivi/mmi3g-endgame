#ifndef CMOSTFBLOCK_H
#define CMOSTFBLOCK_H

#pragma interface

#include "CMostPropertyBase.h"

class CMostPropertyMap {
public:
    int find(const unsigned short &functionId) const __asm__("FUN_081abe88");
    int remove(const unsigned short &functionId) __asm__("FUN_081abf60");
    void insert(const unsigned short &functionId, CMostPropertyBase *const &property) __asm__("FUN_081ac20c");
    int m_0[15];
};

class CMostFblock {
public:
    CMostFblock(unsigned char instance);
    virtual ~CMostFblock();

protected:
    unsigned char m_instance;
    int m_8[6];
    CMostPropertyMap m_properties;
};

class CMostStandardFblock : public CMostFblock {
public:
    CMostStandardFblock(unsigned char instance);
    virtual ~CMostStandardFblock();

private:
    int m_standardProperties[1440];
};

#endif
