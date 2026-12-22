/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#include "../most/CHBLogFuncBase.h"

template <int size>
class CHBLogDevDataDisplayFunction : public CHBLogFuncBase {
public:
    CHBLogDevDataDisplayFunction();

private:
    char m_parameters[size - sizeof(CHBLogFuncBase)];
};

class CHBLogDevDataDisplay : public CHBLogDevBase {
public:
    CHBLogDevDataDisplay(unsigned char fblockId, unsigned char instanceId, CHBEventHandler *handler);
    void registerFunctions() __asm__("FUN_09203f98");

private:
    int m_80[3];
    CHBLogDevDataDisplayFunction<520> m_function300;
    CHBLogDevDataDisplayFunction<712> m_function302;
    CHBLogDevDataDisplayFunction<496> m_function330;
    CHBLogDevDataDisplayFunction<496> m_function332;
    CHBLogDevDataDisplayFunction<448> m_function336;
    CHBLogDevDataDisplayFunction<516> m_function3dc;
    CHBLogDevDataDisplayFunction<448> m_function3de;
    CHBLogDevDataDisplayFunction<424> m_function3da;
    CHBLogDevDataDisplayFunction<540> m_function3e0;
    CHBLogDevDataDisplayFunction<448> m_function3e2;
    CHBLogDevDataDisplayFunction<472> m_function3e4;
    CHBLogDevDataDisplayFunction<560> m_function390;
    CHBLogDevDataDisplayFunction<496> m_function394;
    CHBLogDevDataDisplayFunction<440> m_function405;
};

void CHBLogDevDataDisplay::registerFunctions()
{
    m_function300.setDevice(this);
    m_function302.setDevice(this);
    m_function330.setDevice(this);
    m_function332.setDevice(this);
    m_function336.setDevice(this);
    m_function3dc.setDevice(this);
    m_function3de.setDevice(this);
    m_function3da.setDevice(this);
    m_function3e0.setDevice(this);
    m_function3e2.setDevice(this);
    m_function3e4.setDevice(this);
    m_function390.setDevice(this);
    m_function394.setDevice(this);
    m_function405.setDevice(this);
    unsigned short id = 0;
    id = m_function300.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function300);
    id = m_function302.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function302);
    id = m_function330.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function330);
    id = m_function332.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function332);
    id = m_function336.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function336);
    id = m_function3dc.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function3dc);
    id = m_function3de.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function3de);
    id = m_function3da.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function3da);
    id = m_function3e0.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function3e0);
    id = m_function3e2.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function3e2);
    id = m_function3e4.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function3e4);
    id = m_function390.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function390);
    id = m_function394.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function394);
    id = m_function405.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function405);
}
