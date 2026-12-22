/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#include "../most/CHBLogFuncBase.h"

template <int size>
class CHBLogDevMmePlayerFunction : public CHBLogFuncBase {
public:
    CHBLogDevMmePlayerFunction();

private:
    char m_parameters[size - sizeof(CHBLogFuncBase)];
};

class CHBLogDevMmePlayer : public CHBLogDevBase {
public:
    CHBLogDevMmePlayer(unsigned char fblockId, unsigned char instanceId, CHBEventHandler *handler);
    void registerFunctions(unsigned char fblockId) __asm__("FUN_09207ac8");

private:
    char m_80[9604];
    CHBLogDevMmePlayerFunction<548> m_function111;
    CHBLogDevMmePlayerFunction<456> m_function112;
    CHBLogDevMmePlayerFunction<496> m_functioncff;
    CHBLogDevMmePlayerFunction<448> m_functioncfd;
    CHBLogDevMmePlayerFunction<496> m_functioncfe;
    CHBLogDevMmePlayerFunction<472> m_functioncec;
    CHBLogDevMmePlayerFunction<496> m_functioncdf;
    CHBLogDevMmePlayerFunction<656> m_functioncde;
    CHBLogDevMmePlayerFunction<472> m_functioncdd;
    CHBLogDevMmePlayerFunction<496> m_function461;
    CHBLogDevMmePlayerFunction<552> m_function462;
    CHBLogDevMmePlayerFunction<448> m_function463;
    CHBLogDevMmePlayerFunction<448> m_function465;
    CHBLogDevMmePlayerFunction<448> m_function460;
    CHBLogDevMmePlayerFunction<472> m_function466;
    CHBLogDevMmePlayerFunction<496> m_function114;
    CHBLogDevMmePlayerFunction<588> m_function110;
    CHBLogDevMmePlayerFunction<696> m_function117;
    CHBLogDevMmePlayerFunction<440> m_function107;
};

void CHBLogDevMmePlayer::registerFunctions(unsigned char fblockId)
{
    m_fblockId = fblockId;
    m_function111.setDevice(this);
    m_function112.setDevice(this);
    m_functioncff.setDevice(this);
    m_functioncfd.setDevice(this);
    m_functioncfe.setDevice(this);
    m_functioncec.setDevice(this);
    m_functioncdf.setDevice(this);
    m_functioncde.setDevice(this);
    m_functioncdd.setDevice(this);
    m_function461.setDevice(this);
    m_function462.setDevice(this);
    m_function463.setDevice(this);
    m_function465.setDevice(this);
    m_function460.setDevice(this);
    m_function466.setDevice(this);
    m_function114.setDevice(this);
    m_function110.setDevice(this);
    m_function117.setDevice(this);
    m_function107.setDevice(this);
    unsigned short id = 0;
    id = m_function111.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function111);
    id = m_function112.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function112);
    id = m_functioncff.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functioncff);
    id = m_functioncfd.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functioncfd);
    id = m_functioncfe.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functioncfe);
    id = m_functioncec.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functioncec);
    id = m_functioncdf.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functioncdf);
    id = m_functioncde.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functioncde);
    id = m_functioncdd.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functioncdd);
    id = m_function461.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function461);
    id = m_function462.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function462);
    id = m_function463.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function463);
    id = m_function465.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function465);
    id = m_function460.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function460);
    id = m_function466.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function466);
    id = m_function114.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function114);
    id = m_function110.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function110);
    id = m_function117.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function117);
    id = m_function107.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function107);
}
