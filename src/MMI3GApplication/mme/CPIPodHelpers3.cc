/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CPIPodSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void *target);
};

void ipodRefresh(void *self) __asm__("FUN_087bd01c");

struct CPIPodRequester {
    void refresh() __asm__("FUN_087bd120");

    char m_pad0[0x40c];
    CPIPodSink *m_sink;
    char m_target[4];
};

void CPIPodRequester::refresh()
{
    m_sink->v5(&m_target);
    ipodRefresh(this);
}
