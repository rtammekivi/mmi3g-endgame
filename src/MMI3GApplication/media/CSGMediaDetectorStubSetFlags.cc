/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CSGMediaDetectorStubPre {
    char m_0[120];
};

struct CSGMediaDetectorStubFlags {
    char m_0[40];
    int m_40;
    int m_44;
};

struct CSGMediaDetectorStubT08467f9c {
    bool eq(const CSGMediaDetectorStubT08467f9c &v) __asm__("FUN_08467f9c");
    int assign(const CSGMediaDetectorStubT08467f9c &v) __asm__("FUN_084681bc");
    char m_raw[16];
};

struct CSGMediaDetectorStubT08468040 {
    bool eq(const CSGMediaDetectorStubT08468040 &v) __asm__("FUN_08468040");
    int assign(const CSGMediaDetectorStubT08468040 &v) __asm__("FUN_08468290");
    char m_raw[16];
};

class CSGMediaDetectorStub : public CSGMediaDetectorStubPre, public CSGMediaDetectorStubFlags {
public:
    virtual void vf0();
    void setc0000001(const CSGMediaDetectorStubT08467f9c &v) __asm__("FUN_084683a8");
    void setc0000000(const CSGMediaDetectorStubT08468040 &v) __asm__("FUN_08468404");
    void notify(unsigned id) __asm__("FUN_084682d0");

private:
    CSGMediaDetectorStubT08467f9c &obj08467f9c() { return *(CSGMediaDetectorStubT08467f9c *)((char *)this + 108); }
    CSGMediaDetectorStubT08468040 &obj08468040() { return *(CSGMediaDetectorStubT08468040 *)((char *)this + 140); }
};

void CSGMediaDetectorStub::setc0000001(const CSGMediaDetectorStubT08467f9c &v)
{
    if (m_40 != 2 || !obj08467f9c().eq(v)) {
        obj08467f9c().assign(v);
        notify(0xc0000001);
    }
}

void CSGMediaDetectorStub::setc0000000(const CSGMediaDetectorStubT08468040 &v)
{
    if (m_44 != 2 || !obj08468040().eq(v)) {
        obj08468040().assign(v);
        notify(0xc0000000);
    }
}
