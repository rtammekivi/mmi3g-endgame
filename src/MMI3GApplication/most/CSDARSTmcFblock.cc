/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 */
#pragma interface

#include "CMostFblock.h"

class CSDARSTmcFunction : public CMostPropertyBase {
public:
    CSDARSTmcFunction();
    virtual ~CSDARSTmcFunction();
    void setFblock(CMostFblock *fblock) __asm__("FUN_08186e9c");
    unsigned short functionId() const __asm__("FUN_08186e88");
    void activate() __asm__("FUN_08c5f154");

    int m_4[5];
    unsigned short m_functionId;
};

template <int SIZE>
class CSDARSTmcFunctionOf : public CSDARSTmcFunction {
public:
    CSDARSTmcFunctionOf();
    virtual ~CSDARSTmcFunctionOf();

private:
    int m_28[(SIZE - 28) / 4];
};

class CSDARSTmcFblock : public CMostFblock {
public:
    CSDARSTmcFblock();
    virtual ~CSDARSTmcFblock();
    void registerFunctions() __asm__("FUN_081faed8");

private:
    CSDARSTmcFunctionOf<448> m_property1;
    CSDARSTmcFunctionOf<552> m_property2;
    CSDARSTmcFunctionOf<572> m_property3;
    CSDARSTmcFunctionOf<468> m_property4;
    CSDARSTmcFunctionOf<572> m_property5;
    CSDARSTmcFunctionOf<500> m_propertyF02;
    CSDARSTmcFunctionOf<596> m_propertyF51;
    CSDARSTmcFunctionOf<480> m_property8;
    CSDARSTmcFunctionOf<452> m_property8a0;
    CSDARSTmcFunctionOf<548> m_activeRecords;
    CSDARSTmcFunctionOf<624> m_property11;
    CSDARSTmcFunctionOf<556> m_property12;
    CSDARSTmcFunctionOf<532> m_property13;
    CSDARSTmcFunctionOf<508> m_property14;
    CSDARSTmcFunctionOf<600> m_serviceList;
};

void CSDARSTmcFblock::registerFunctions()
{
    m_property1.setFblock(this);
    m_property2.setFblock(this);
    m_property3.setFblock(this);
    m_property4.setFblock(this);
    m_property5.setFblock(this);
    m_propertyF02.setFblock(this);
    m_propertyF51.setFblock(this);
    m_property8.setFblock(this);
    m_property8a0.setFblock(this);
    m_activeRecords.setFblock(this);
    m_property11.setFblock(this);
    m_property12.setFblock(this);
    m_property13.setFblock(this);
    m_property14.setFblock(this);
    m_serviceList.setFblock(this);
    m_serviceList.activate();
    m_properties.insert(m_property11.functionId(), &m_property11);
    m_properties.insert(m_property12.functionId(), &m_property12);
    m_properties.insert(m_property13.functionId(), &m_property13);
    m_properties.insert(m_property14.functionId(), &m_property14);
    m_properties.insert(m_serviceList.functionId(), &m_serviceList);
    m_property8a0.m_functionId = 0x8a0;
    unsigned short id = 0;
    id = m_property1.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property1);
    id = m_property2.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property2);
    id = m_property3.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property3);
    id = m_property4.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property4);
    id = m_property5.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property5);
    id = m_propertyF02.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyF02);
    id = m_propertyF51.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyF51);
    id = m_property8.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property8);
    id = m_property8a0.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property8a0);
    id = m_activeRecords.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_activeRecords);
    m_activeRecords.activate();
}
