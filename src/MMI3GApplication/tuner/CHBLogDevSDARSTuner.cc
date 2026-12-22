/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#include "../most/CHBLogFuncBase.h"

template <int size>
class CHBLogDevSDARSTunerFunction : public CHBLogFuncBase {
public:
    CHBLogDevSDARSTunerFunction();

private:
    char m_parameters[size - sizeof(CHBLogFuncBase)];
};

class CHBLogDevSDARSTuner : public CHBLogDevBase {
public:
    CHBLogDevSDARSTuner(unsigned char fblockId, unsigned char instanceId, CHBEventHandler *handler);
    void registerFunctions() __asm__("FUN_0920b6a4");

private:
    int m_80[3];
    CHBLogDevSDARSTunerFunction<448> m_function215;
    CHBLogDevSDARSTunerFunction<472> m_function216;
    CHBLogDevSDARSTunerFunction<488> m_function414;
    CHBLogDevSDARSTunerFunction<500> m_functionf02;
    CHBLogDevSDARSTunerFunction<536> m_functionf11;
    CHBLogDevSDARSTunerFunction<620> m_functionf12;
    CHBLogDevSDARSTunerFunction<788> m_functionf15;
    CHBLogDevSDARSTunerFunction<472> m_functionf20;
    CHBLogDevSDARSTunerFunction<504> m_functionf50;
    CHBLogDevSDARSTunerFunction<620> m_functionf51;
    CHBLogDevSDARSTunerFunction<528> m_functionfa0;
    CHBLogDevSDARSTunerFunction<472> m_functionfa1;
    CHBLogDevSDARSTunerFunction<472> m_functionfa2;
    CHBLogDevSDARSTunerFunction<440> m_functionfa3;
};

void CHBLogDevSDARSTuner::registerFunctions()
{
    m_function215.setDevice(this);
    m_function216.setDevice(this);
    m_function414.setDevice(this);
    m_functionf02.setDevice(this);
    m_functionf11.setDevice(this);
    m_functionf12.setDevice(this);
    m_functionf15.setDevice(this);
    m_functionf20.setDevice(this);
    m_functionf50.setDevice(this);
    m_functionf51.setDevice(this);
    m_functionfa0.setDevice(this);
    m_functionfa1.setDevice(this);
    m_functionfa2.setDevice(this);
    m_functionfa3.setDevice(this);
    unsigned short id = 0;
    id = m_function215.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function215);
    id = m_function216.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function216);
    id = m_function414.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function414);
    id = m_functionf02.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf02);
    id = m_functionf11.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf11);
    id = m_functionf12.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf12);
    id = m_functionf15.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf15);
    id = m_functionf20.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf20);
    id = m_functionf50.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf50);
    id = m_functionf51.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf51);
    id = m_functionfa0.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionfa0);
    id = m_functionfa1.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionfa1);
    id = m_functionfa2.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionfa2);
    id = m_functionfa3.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionfa3);
}
