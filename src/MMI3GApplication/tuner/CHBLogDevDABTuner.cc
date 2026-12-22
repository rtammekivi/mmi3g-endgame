/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#include "../most/CHBLogFuncPropDynamicArrayOfRecord.h"

template <int size>
class CHBLogDevDABTunerFunction : public CHBLogFuncBase {
public:
    CHBLogDevDABTunerFunction();

private:
    char m_parameters[size - sizeof(CHBLogFuncBase)];
};

class CHBLogDevDABTunerListFunction : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CHBLogDevDABTunerListFunction();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CHBLogDevDABTuner : public CHBLogDevBase {
public:
    CHBLogDevDABTuner(unsigned char fblockId, unsigned char instanceId, CHBEventHandler *handler);
    void registerFunctions() __asm__("FUN_09200fbc");

private:
    int m_80[3];
    CHBLogDevDABTunerFunction<552> m_function221;
    CHBLogDevDABTunerFunction<600> m_function222;
    CHBLogDevDABTunerFunction<624> m_functionf02;
    CHBLogDevDABTunerListFunction m_function210;
    CHBLogDevDABTunerListFunction m_functionf03;
    CHBLogDevDABTunerListFunction m_functionf04;
    CHBLogDevDABTunerListFunction m_function213;
    CHBLogDevDABTunerFunction<496> m_function400;
    CHBLogDevDABTunerListFunction m_function402;
    CHBLogDevDABTunerFunction<448> m_functionf09;
    CHBLogDevDABTunerFunction<448> m_functionf0c;
    CHBLogDevDABTunerListFunction m_functionf05;
    CHBLogDevDABTunerFunction<448> m_function430;
    CHBLogDevDABTunerListFunction m_function500;
    CHBLogDevDABTunerListFunction m_function510;
    CHBLogDevDABTunerListFunction m_function520;
    CHBLogDevDABTunerFunction<552> m_functionf06;
    CHBLogDevDABTunerFunction<448> m_functionf07;
    CHBLogDevDABTunerFunction<448> m_functionf08;
    CHBLogDevDABTunerFunction<620> m_functionf0a;
    CHBLogDevDABTunerListFunction m_functionf0b;
    CHBLogDevDABTunerFunction<596> m_functionf0d;
    CHBLogDevDABTunerFunction<632> m_functionf12;
    CHBLogDevDABTunerListFunction m_functionf13;
    CHBLogDevDABTunerFunction<600> m_functionf15;
    CHBLogDevDABTunerFunction<448> m_functionfa0;
    CHBLogDevDABTunerFunction<444> m_functionfa1;
    CHBLogDevDABTunerFunction<544> m_functionc02;
    CHBLogDevDABTunerFunction<624> m_function080;
    CHBLogDevDABTunerFunction<440> m_function081;
};

void CHBLogDevDABTuner::registerFunctions()
{
    m_function221.setDevice(this);
    m_function222.setDevice(this);
    m_functionf02.setDevice(this);
    m_function210.setDevice(this);
    m_functionf03.setDevice(this);
    m_functionf04.setDevice(this);
    m_function213.setDevice(this);
    m_function400.setDevice(this);
    m_function402.setDevice(this);
    m_functionf09.setDevice(this);
    m_functionf0c.setDevice(this);
    m_functionf05.setDevice(this);
    m_function430.setDevice(this);
    m_function500.setDevice(this);
    m_function510.setDevice(this);
    m_function520.setDevice(this);
    m_functionf06.setDevice(this);
    m_functionf07.setDevice(this);
    m_functionf08.setDevice(this);
    m_functionf0a.setDevice(this);
    m_functionf0b.setDevice(this);
    m_functionf0d.setDevice(this);
    m_functionf12.setDevice(this);
    m_functionf13.setDevice(this);
    m_functionf15.setDevice(this);
    m_functionfa0.setDevice(this);
    m_functionfa1.setDevice(this);
    m_functionc02.setDevice(this);
    m_function080.setDevice(this);
    m_function081.setDevice(this);
    m_functions.insert(m_function080.functionId(), &m_function080);
    m_functions.insert(m_function081.functionId(), &m_function081);
    unsigned short id = 0;
    id = m_function221.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function221);
    id = m_function222.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function222);
    id = m_functionf02.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf02);
    id = m_function210.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function210);
    id = m_functionf03.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf03);
    id = m_functionf04.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf04);
    id = m_function213.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function213);
    id = m_function400.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function400);
    id = m_function402.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function402);
    id = m_functionf09.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf09);
    id = m_functionf0c.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf0c);
    id = m_functionf05.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf05);
    id = m_function430.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function430);
    id = m_function500.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function500);
    id = m_function510.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function510);
    id = m_function520.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function520);
    id = m_functionf06.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf06);
    id = m_functionf07.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf07);
    id = m_functionf08.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf08);
    id = m_functionf0a.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf0a);
    id = m_functionf0b.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf0b);
    id = m_functionf0d.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf0d);
    id = m_functionf12.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf12);
    id = m_functionf13.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf13);
    id = m_functionf15.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionf15);
    id = m_functionfa0.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionfa0);
    id = m_functionfa1.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionfa1);
    id = m_functionc02.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_functionc02);
    m_function210.createEndRecord();
    m_functionf03.createEndRecord();
    m_functionf04.createEndRecord();
    m_function213.createEndRecord();
    m_function402.createEndRecord();
    m_functionf05.createEndRecord();
    m_function500.createEndRecord();
    m_function510.createEndRecord();
    m_function520.createEndRecord();
    m_functionf0b.createEndRecord();
    m_functionf13.createEndRecord();
}
