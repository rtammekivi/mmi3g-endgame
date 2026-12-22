/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#include "../most/CHBLogFuncBase.h"

template <int size>
class CHBLogDevBluetoothFunction : public CHBLogFuncBase {
public:
    CHBLogDevBluetoothFunction();

private:
    char m_parameters[size - sizeof(CHBLogFuncBase)];
};

class CHBLogDevBluetoothFunctions : public CHBLogDevBase {
public:
    CHBLogDevBluetoothFunctions(unsigned char fblockId, unsigned char instanceId, CHBEventHandler *handler);
    void registerFunctions() __asm__("FUN_08ffafd0");

private:
    int m_80[3];
    CHBLogDevBluetoothFunction<496> m_function200;
    CHBLogDevBluetoothFunction<540> m_function201;
    CHBLogDevBluetoothFunction<552> m_function210;
    CHBLogDevBluetoothFunction<520> m_function220;
    CHBLogDevBluetoothFunction<500> m_function221;
    CHBLogDevBluetoothFunction<548> m_function223;
    CHBLogDevBluetoothFunction<636> m_function224;
    CHBLogDevBluetoothFunction<540> m_function401;
    CHBLogDevBluetoothFunction<472> m_function402;
    CHBLogDevBluetoothFunction<608> m_function423;
    CHBLogDevBluetoothFunction<448> m_function424;
    CHBLogDevBluetoothFunction<616> m_function433;
    CHBLogDevBluetoothFunction<480> m_function434;
    CHBLogDevBluetoothFunction<536> m_function440;
    CHBLogDevBluetoothFunction<548> m_function441;
    CHBLogDevBluetoothFunction<548> m_function442;
    CHBLogDevBluetoothFunction<664> m_function444;
    CHBLogDevBluetoothFunction<628> m_function445;
    CHBLogDevBluetoothFunction<520> m_functionc01;
    CHBLogDevBluetoothFunction<456> m_functionc02;
    CHBLogDevBluetoothFunction<496> m_functionc04;
    CHBLogDevBluetoothFunction<584> m_functionc05;
    CHBLogDevBluetoothFunction<496> m_functionc06;
    CHBLogDevBluetoothFunction<596> m_functionc07;
    CHBLogDevBluetoothFunction<548> m_functionc08;
    CHBLogDevBluetoothFunction<572> m_functionc09;
    CHBLogDevBluetoothFunction<504> m_functionc0a;
    CHBLogDevBluetoothFunction<568> m_functionc0b;
    CHBLogDevBluetoothFunction<448> m_functionc0e;
    CHBLogDevBluetoothFunction<568> m_functionc0f;
    CHBLogDevBluetoothFunction<568> m_functionc10;
    CHBLogDevBluetoothFunction<504> m_functionc11;
    CHBLogDevBluetoothFunction<548> m_functionc12;
    CHBLogDevBluetoothFunction<480> m_functionc13;
    CHBLogDevBluetoothFunction<440> m_functionc14;
};

void CHBLogDevBluetoothFunctions::registerFunctions()
{
    m_function200.setDevice(this);
    m_function201.setDevice(this);
    m_function210.setDevice(this);
    m_function220.setDevice(this);
    m_function221.setDevice(this);
    m_function223.setDevice(this);
    m_function224.setDevice(this);
    m_function401.setDevice(this);
    m_function402.setDevice(this);
    m_function423.setDevice(this);
    m_function424.setDevice(this);
    m_function433.setDevice(this);
    m_function434.setDevice(this);
    m_function440.setDevice(this);
    m_function441.setDevice(this);
    m_function442.setDevice(this);
    m_function444.setDevice(this);
    m_function445.setDevice(this);
    m_functionc01.setDevice(this);
    m_functionc02.setDevice(this);
    m_functionc04.setDevice(this);
    m_functionc05.setDevice(this);
    m_functionc06.setDevice(this);
    m_functionc07.setDevice(this);
    m_functionc08.setDevice(this);
    m_functionc09.setDevice(this);
    m_functionc0a.setDevice(this);
    m_functionc0b.setDevice(this);
    m_functionc0e.setDevice(this);
    m_functionc0f.setDevice(this);
    m_functionc10.setDevice(this);
    m_functionc11.setDevice(this);
    m_functionc12.setDevice(this);
    m_functionc13.setDevice(this);
    m_functionc14.setDevice(this);
    unsigned short id = 0;
    id = m_function200.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function200);
    id = m_function201.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function201);
    id = m_function210.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function210);
    id = m_function220.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function220);
    id = m_function221.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function221);
    id = m_function223.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function223);
    id = m_function224.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function224);
    id = m_function401.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function401);
    id = m_function402.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function402);
    id = m_function423.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function423);
    id = m_function424.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function424);
    id = m_function433.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function433);
    id = m_function434.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function434);
    id = m_function440.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function440);
    id = m_function441.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function441);
    id = m_function442.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function442);
    id = m_function444.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function444);
    id = m_function445.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function445);
    id = m_functionc01.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc01);
    id = m_functionc02.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc02);
    id = m_functionc04.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc04);
    id = m_functionc05.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc05);
    id = m_functionc06.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc06);
    id = m_functionc07.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc07);
    id = m_functionc08.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc08);
    id = m_functionc09.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc09);
    id = m_functionc0a.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc0a);
    id = m_functionc0b.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc0b);
    id = m_functionc0e.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc0e);
    id = m_functionc0f.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc0f);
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
    id = m_functionc13.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc13);
    id = m_functionc14.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc14);
}
