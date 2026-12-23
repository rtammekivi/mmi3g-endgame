/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN6TVCmd2C1Ev=0x08474888 _ZN5TVCmdC1Ev=0x084748a6 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceVMAvailable __asm__("d_09d08574");
extern const char msgVMAvailable[] __asm__("s_09715e1c");
extern const char msgVMNotAvailable[] __asm__("s_09715e2c");
extern const CHBTraceInfo traceMiscA __asm__("d_09d08808");
extern const CHBTraceInfo traceMiscB __asm__("d_09d0855c");
extern const CHBTraceInfo traceMiscC __asm__("d_09d08814");
extern const CHBTraceInfo traceMiscD __asm__("d_09d08580");
extern const CHBTraceInfo traceMiscE __asm__("d_09d0882c");
extern const CHBTraceInfo traceMiscH __asm__("d_09d08568");
extern const char msgMiscH[] __asm__("s_09715dcc");
extern const CHBTraceInfo traceMiscI __asm__("d_09d087a8");
extern const char msgMiscI[] __asm__("s_09718890");
extern const CHBTraceInfo traceMiscK __asm__("d_09d087b4");
extern const char msgMiscK[] __asm__("s_097188b0");
extern const char msgMiscB[] __asm__("s_09715ea4");
extern const char msgMiscC[] __asm__("s_09718440");
extern const char msgMiscD[] __asm__("s_09715e60");


struct TVCmd {
    int m_0;
    char m_4;
    char m_5;
    TVCmd();
};

struct TVCmd2 {
    int m_0;
    char m_4;
    int m_8;
    TVCmd2();
};

struct TVSink {
    void post2(const TVCmd2 &c) __asm__("FUN_084783b4");
    void post(const TVCmd &c) __asm__("FUN_0847842c");
    void apply(int v) __asm__("FUN_084780dc");
    void applyByte(const char &b) __asm__("FUN_084781e8");
    void applyMode(int v) __asm__("FUN_08478258");
    char m_0[0x134];
    char m_134[4];
    char m_138[0x10c];
    int m_244;
};

struct TVSub {
    char m_0[36];
    int m_24;
    char m_28[16];
    int m_38;
};

struct TVHead {
    char m_0[64];
};

struct TVInfo : TVHead, TVSub {
};

struct TVMsg {
    char m_0[20];
    TVInfo *m_14;
    int m_18;
    unsigned m_1c;
};

struct TVSink2 {
    int query(char *a, char *b, unsigned char *c, unsigned char *d) __asm__("FUN_0847dd3c");
    void release(char *arg) __asm__("FUN_0847ddb8");
};

class CTVTunerPresCtrl {
public:
    void forward(const int &v) __asm__("FUN_089b6a8c");
    void forwardByte(const int &v) __asm__("FUN_089b6a2c");
    void release() __asm__("FUN_089b22c4");
    void dispatch(const TVMsg &m) __asm__("FUN_089b2260");
    void handle(const TVMsg &m) __asm__("FUN_089b21d8");
    void send() __asm__("FUN_089b214c");
    void postMode(const int &a, const int &b) __asm__("FUN_089b6f00");
    void postCmd(const char &v) __asm__("FUN_089b6e84");
    void forwardMode(const int &v) __asm__("FUN_089b67c0");
    int convertB(const int &v) __asm__("FUN_089b5e58");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    char m_0[0x36c];
    TVSink *m_sink;
    TVSink2 *m_370;
    char m_374[0xc];
    char m_380[4];
    unsigned char m_384;
    unsigned char m_385;
    char m_386[0x32];
    int m_3b8;
};

void CTVTunerPresCtrl::forward(const int &v)
{
    CHBTrace trace(&traceMiscA);
    m_sink->apply(v ^ 1);
}

void CTVTunerPresCtrl::forwardByte(const int &v)
{
    CHBTrace trace(&traceMiscC);
    trace.info(msgMiscC, v);
    char b = v;
    m_sink->applyByte(b);
}

void CTVTunerPresCtrl::release()
{
    CHBTrace trace(&traceMiscB);
    trace.info(msgMiscB);
    m_370->release(m_380);
    m_3b8 = 0;
}

void CTVTunerPresCtrl::dispatch(const TVMsg &m)
{
    CHBTrace trace(&traceMiscD);
    if (m.m_1c == 0xc0000000)
        handle(m);
    else
        trace.error(msgMiscD);
}

void CTVTunerPresCtrl::forwardMode(const int &v)
{
    CHBTrace trace(&traceMiscE);
    if (v != 0)
        m_sink->applyMode(convertB(v));
}

void CTVTunerPresCtrl::send()
{
    CHBTrace trace(&traceMiscH);
    trace.info(msgMiscH, m_384, m_385);
    m_370->query((char *)this + 0x260, m_380, &m_384, &m_385);
    m_3b8 = 1;
}

void CTVTunerPresCtrl::postCmd(const char &v)
{
    CHBTrace trace(&traceMiscI);
    trace.info(msgMiscI, v);
    TVCmd cmd;
    cmd.m_0 = 1;
    cmd.m_4 = 'A';
    cmd.m_5 = v;
    m_sink->post(cmd);
}

void CTVTunerPresCtrl::postMode(const int &a, const int &b)
{
    CHBTrace trace(&traceMiscK);
    trace.info(msgMiscK, a, b);
    TVCmd2 cmd;
    cmd.m_0 = 1;
    cmd.m_4 = a;
    cmd.m_8 = 255;
    switch (b) {
    case 1:
        cmd.m_8 = 0;
        break;
    case 2:
        cmd.m_8 = 1;
        break;
    case 3:
        cmd.m_8 = 2;
        break;
    case 4:
        cmd.m_8 = 3;
        break;
    }
    if (cmd.m_8 != 255)
        m_sink->post2(cmd);
}

void CTVTunerPresCtrl::handle(const TVMsg &m)
{
    CHBTrace trace(&traceVMAvailable);
    TVInfo *info = m.m_14;
    if (info) {
        TVSub *sub = info;
        int kind = sub->m_38;
        const int &ref = sub->m_24;
        int flag = ref;
        if (kind == 2) {
            if (flag) {
                trace.info(msgVMAvailable);
                send();
            }
        } else {
            trace.info(msgVMNotAvailable);
        }
    }
}
