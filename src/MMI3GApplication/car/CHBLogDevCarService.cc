/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#include "../most/CHBLogFuncBase.h"

template <int size>
class CHBLogDevCarServiceFunction : public CHBLogFuncBase {
public:
    CHBLogDevCarServiceFunction();

private:
    char m_parameters[size - sizeof(CHBLogFuncBase)];
};

class CHBLogDevCarService : public CHBLogDevBase {
public:
    CHBLogDevCarService(unsigned char fblockId, unsigned char instanceId, CHBEventHandler *handler);
    void registerFunctions() __asm__("FUN_091f7ab0");

private:
    int m_80[3];
    CHBLogDevCarServiceFunction<640> m_functionc0a;
    CHBLogDevCarServiceFunction<492> m_functionc1d;
    CHBLogDevCarServiceFunction<496> m_functionc0c;
    CHBLogDevCarServiceFunction<472> m_functionc0d;
    CHBLogDevCarServiceFunction<520> m_functionc0e;
    CHBLogDevCarServiceFunction<544> m_functionc10;
    CHBLogDevCarServiceFunction<448> m_functionc11;
    CHBLogDevCarServiceFunction<732> m_functionc12;
    CHBLogDevCarServiceFunction<492> m_functionc33;
    CHBLogDevCarServiceFunction<492> m_functionc34;
    CHBLogDevCarServiceFunction<440> m_functionc37;
};

void CHBLogDevCarService::registerFunctions()
{
    m_functionc0a.setDevice(this);
    m_functionc1d.setDevice(this);
    m_functionc0c.setDevice(this);
    m_functionc0d.setDevice(this);
    m_functionc0e.setDevice(this);
    m_functionc10.setDevice(this);
    m_functionc11.setDevice(this);
    m_functionc12.setDevice(this);
    m_functionc33.setDevice(this);
    m_functionc34.setDevice(this);
    m_functionc37.setDevice(this);
    unsigned short id = 0;
    id = m_functionc0a.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc0a);
    id = m_functionc1d.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc1d);
    id = m_functionc0c.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc0c);
    id = m_functionc0d.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc0d);
    id = m_functionc0e.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc0e);
    id = m_functionc10.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc10);
    id = m_functionc11.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc11);
    id = m_functionc12.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc12);
    id = m_functionc33.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc33);
    id = m_functionc34.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc34);
    id = m_functionc37.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc37);
}
