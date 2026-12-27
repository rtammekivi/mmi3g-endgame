/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc _ZN19CIOCPersistenceBaseC2Ev=0x08075388 _ZN17CIOLogDevConsumerC2Ev=0x080b44a4 _ZN17CIOCTimerListenerC2Ev=0x0808581c _ZN14CIOCSwitchDataC1Ev=0x0890e250 _ZN11CIOCRequestC1Ev=0x08905b54 _ZN12CIOCDataListC1Ev=0x0835cd10 _ZN9CIOCDelayC1EP17CIOCTimerListener=0x08094968 _ZTV17CIOCPresCtrlOnOff=0x096c2fd8 _ZN17CIOCPresCtrlOnOffC1EPv=0x0890f9c8 */
#pragma interface

class CIOCPersistenceBase {
public:
    CIOCPersistenceBase();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();

private:
    int m_4[4];
};

class CIOLogDevConsumer {
public:
    CIOLogDevConsumer();
    virtual void onEvent();
    virtual void vf04();
    virtual void vf08();

private:
    int m_4[3];
};

class CIOCTimerListener {
public:
    CIOCTimerListener();
    virtual void onTimeout();

private:
    int m_4[3];
};

class CIOCSwitchData {
public:
    CIOCSwitchData();

private:
    int m_0[10];
};

class CIOCRequest {
public:
    CIOCRequest();

private:
    int m_0[13];
};

class CIOCDataList {
public:
    CIOCDataList();

private:
    int m_0[4];
};

class CIOCDelay {
public:
    CIOCDelay(CIOCTimerListener *listener);
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

private:
    int m_0[4];
};

struct CIOCCounters {
    int m_a;
    int m_b;
    int m_c;
};

struct CIOCFlags {
    unsigned char m_a;
    unsigned char m_b;
};

void *createIOLogDev(int instance, CIOLogDevConsumer *consumer, int options) __asm__("FUN_084dff14");

class CIOCPresCtrlOnOff : public CIOCPersistenceBase, public CIOLogDevConsumer, public CIOCTimerListener {
public:
    CIOCPresCtrlOnOff(void *context);
    virtual void vf00();
    virtual void onEvent();
    virtual void onTimeout();

private:
    void load() __asm__("FUN_0890e76c");

    void *m_context;
    void *m_logDev;
    int m_60;
    CIOCSwitchData m_switches;
    signed char m_104;
    signed char m_105;
    signed char m_106;
    signed char m_107;
    signed char m_108;
    signed char m_109;
    signed char m_110;
    signed char m_111;
    CIOCCounters m_counters;
    CIOCFlags m_flags;
    unsigned char m_126;
    unsigned char m_127[3];
    unsigned short m_130[3];
    int m_136[3];
    int m_148[5];
    CIOCRequest m_request;
    int m_220;
    int m_224;
    CIOCDataList m_228;
    CIOCDataList m_244;
    CIOCDataList m_260;
    unsigned char m_276[5];
    unsigned char m_281[3];
    CIOCDelay *m_timers[4];
    unsigned char m_300;
    unsigned char m_301;
    unsigned char m_302[6];
    unsigned short m_308;
    int m_312;
};

CIOCPresCtrlOnOff::CIOCPresCtrlOnOff(void *context)
    : m_context(context), m_logDev(createIOLogDev(1, this, 0)), m_60(0), m_104(-1), m_105(-1), m_106(-1), m_107(-1),
      m_108(-1), m_109(-1), m_110(-1), m_111(-1), m_counters(), m_flags(), m_126(0), m_127(), m_130(), m_136(), m_148(),
      m_220(0), m_224(0), m_276(), m_281(), m_timers(), m_300(0), m_301(0), m_302(), m_308(0), m_312(0)
{
    load();
    for (unsigned char i = 0; i < 4; i++)
        m_timers[i] = new CIOCDelay(this);
    for (unsigned char i = 0; i < 5; i++)
        m_148[i] = 0;
    m_counters.m_a = 0;
    m_flags.m_a = 0;
    m_counters.m_b = 0;
    m_counters.m_c = 0;
    m_flags.m_b = 0;
    m_126 = 0;
    m_127[0] = 0;
    m_127[1] = 0;
    m_127[2] = 0;
    m_130[0] = 0;
    m_130[1] = 0;
    m_130[2] = 0;
    m_136[0] = 0;
    m_136[1] = 0;
    m_136[2] = 0;
    m_276[0] = 12;
    m_276[1] = 6;
    m_276[2] = 0;
    m_276[3] = 255;
    m_276[4] = 255;
    m_281[0] = 7;
    m_281[1] = 255;
    m_281[2] = 255;
    m_302[0] = 4;
    m_302[1] = 3;
    m_302[2] = 60;
    m_302[3] = 30;
    m_302[4] = 10;
    m_302[5] = 15;
}
