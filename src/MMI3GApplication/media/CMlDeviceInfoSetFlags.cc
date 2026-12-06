/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CMlDeviceInfoPre {
    char m_0[120];
};

struct CMlDeviceInfoFlags {
    char m_0[24];
    int m_24;
    int m_28;
};

struct CMlDeviceInfoT085f8028 {
    bool eq(const CMlDeviceInfoT085f8028 &v) __asm__("FUN_085f8028");
    int assign(const CMlDeviceInfoT085f8028 &v) __asm__("FUN_085f8558");
    char m_raw[16];
};

struct CMlDeviceInfoT085f80cc {
    bool eq(const CMlDeviceInfoT085f80cc &v) __asm__("FUN_085f80cc");
    int assign(const CMlDeviceInfoT085f80cc &v) __asm__("FUN_085f862c");
    char m_raw[16];
};

class CMlDeviceInfo : public CMlDeviceInfoPre, public CMlDeviceInfoFlags {
public:
    virtual void vf0();
    void setc0000000(const CMlDeviceInfoT085f8028 &v) __asm__("FUN_085f8748");
    void setc0000001(const CMlDeviceInfoT085f80cc &v) __asm__("FUN_085f87a4");
    void notify(unsigned id) __asm__("FUN_085f866c");

private:
    CMlDeviceInfoT085f8028 &obj085f8028() { return *(CMlDeviceInfoT085f8028 *)((char *)this + 108); }
    CMlDeviceInfoT085f80cc &obj085f80cc() { return *(CMlDeviceInfoT085f80cc *)((char *)this + 128); }
};

void CMlDeviceInfo::setc0000000(const CMlDeviceInfoT085f8028 &v)
{
    if (m_24 != 2 || !obj085f8028().eq(v)) {
        obj085f8028().assign(v);
        notify(0xc0000000);
    }
}

void CMlDeviceInfo::setc0000001(const CMlDeviceInfoT085f80cc &v)
{
    if (m_28 != 2 || !obj085f80cc().eq(v)) {
        obj085f80cc().assign(v);
        notify(0xc0000001);
    }
}
