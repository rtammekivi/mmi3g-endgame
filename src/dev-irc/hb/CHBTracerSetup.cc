/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN9CHBTracerC1EPvS0_=0x08068d58 _Znwj=0x0806a470 */
struct CHBTraceRecord;
typedef void (*CHBTraceWriter)(CHBTraceRecord *record);

struct CHBTraceSink {
    CHBTraceWriter m_write;
    int m_4;
};

struct CHBTraceListener {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int isRegistered();
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_0806bc78");
void *hbTraceRegistry() __asm__("FUN_0806c8c0");
void *hbTraceCommandRegistry() __asm__("FUN_08069560");
int hbTraceRestore(int store, CHBTraceListener *listener, int name) __asm__("FUN_0806ca3c");
extern CHBTraceListener nullListener __asm__("d_08076290");

class CHBTracer {
public:
    CHBTracer(void *infos, void *commands);
    void setSink(unsigned char sink, CHBTraceWriter write, int arg) __asm__("FUN_08068ce4");
    static CHBTracer *instance() __asm__("FUN_08068e00");
    void print(int level, int flags, const char *text) __asm__("FUN_08068e90");
    void notify() __asm__("FUN_08068f50");
    void restore() __asm__("FUN_08068ff0");

private:
    int m_name;
    int m_process;
    int m_8;
    int m_12;
    int m_16;
    CHBTraceSink m_sinks[4];
    int m_52;
    int m_56;
    CHBTraceListener *m_listener;
    int m_64[4];
};

extern CHBTracer *s_tracer __asm__("d_08074e64");

void CHBTracer::setSink(unsigned char sink, CHBTraceWriter write, int arg)
{
    if (write) {
        if (sink < 1 || sink > 8)
            hbAssertFailed(802, "CHBTraceHelper.cpp");
        int found = 0;
        unsigned i = 0;
        do {
            if (sink == 1 << i) {
                m_sinks[i].m_write = write;
                m_sinks[i].m_4 = arg;
                found = 1;
            }
            i++;
            if (i >= 4)
                break;
        } while (!found);
    }
}

CHBTracer *CHBTracer::instance()
{
    if (!s_tracer)
        s_tracer = new CHBTracer(hbTraceRegistry(), hbTraceCommandRegistry());
    return s_tracer;
}

void CHBTracer::restore()
{
    if (m_name && m_listener && m_listener != &nullListener) {
        if (m_listener->isRegistered())
            notify();
        else if (hbTraceRestore(m_52, m_listener, m_name))
            print(64, 257, 0);
        else {
            print(64, 259, 0);
            notify();
        }
    }
}
