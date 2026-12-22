/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#include "../most/CHBLogFuncBase.h"

template <int size>
class CHBLogDevTIMTunerFunction : public CHBLogFuncBase {
public:
    CHBLogDevTIMTunerFunction();

private:
    char m_parameters[size - sizeof(CHBLogFuncBase)];
};

class CHBLogDevTIMTuner : public CHBLogDevBase {
public:
    CHBLogDevTIMTuner(unsigned char fblockId, unsigned char instanceId, CHBEventHandler *handler);
    void registerFunctions() __asm__("FUN_0920e53c");

private:
    int m_80[3];
    CHBLogDevTIMTunerFunction<476> m_function200;
    CHBLogDevTIMTunerFunction<584> m_function201;
    CHBLogDevTIMTunerFunction<504> m_function202;
    CHBLogDevTIMTunerFunction<572> m_function203;
    CHBLogDevTIMTunerFunction<488> m_function400;
    CHBLogDevTIMTunerFunction<476> m_function401;
    CHBLogDevTIMTunerFunction<472> m_function402;
    CHBLogDevTIMTunerFunction<448> m_function403;
    CHBLogDevTIMTunerFunction<440> m_function404;
};

void CHBLogDevTIMTuner::registerFunctions()
{
    m_function200.setDevice(this);
    m_function201.setDevice(this);
    m_function202.setDevice(this);
    m_function203.setDevice(this);
    m_function400.setDevice(this);
    m_function401.setDevice(this);
    m_function402.setDevice(this);
    m_function403.setDevice(this);
    m_function404.setDevice(this);
    unsigned short id = 0;
    id = m_function200.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function200);
    id = m_function201.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function201);
    id = m_function202.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function202);
    id = m_function203.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function203);
    id = m_function400.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function400);
    id = m_function401.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function401);
    id = m_function402.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function402);
    id = m_function403.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function403);
    id = m_function404.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function404);
}
