/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9D085d7988C1ERKS_=0x085d761c _ZN9D085d7988D1Ev=0x085d48f0 */
#include "CHBTrace.h"

extern const CHBTraceInfo t085d7988 __asm__("d_09ce1aa4");
extern const char m085d7988[] __asm__("s_0958e63c");

struct T085d7988 {
    int m_0;
    int m_4;
    unsigned short m_8;
};

struct TL085d7988 {
    int m_count;
    int m_capacity;
    T085d7988 *m_data;
    int m_default[3];
    T085d7988 &operator[](int i) __asm__("FUN_085d49d4");
};

struct D085d7988 {
    int m_0;
    TL085d7988 m_tracks;
    D085d7988(const D085d7988 &o);
    ~D085d7988();
};

struct DL085d7988 {
    int m_count;
    int count() const { return m_count; }
    D085d7988 &operator[](int i) __asm__("FUN_085d5d60");
};

struct I085d7988 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void numberOfTracks(int n, int e);
};

class CPExternalMediaPlayerTrackCount {
public:
    void getNumberOfTracks() __asm__("FUN_085d7988");

private:
    int m_0;
    int m_4;
    I085d7988 *m_8;
    char m_c[0xe0];
    DL085d7988 m_ec;
};

void CPExternalMediaPlayerTrackCount::getNumberOfTracks()
{
    CHBTrace trace(&t085d7988);
    int total = 0;
    for (int i = 0; i < m_ec.count(); i++) {
        D085d7988 d = m_ec[i];
        for (int j = 0; j < d.m_tracks.m_count; j++)
            total += d.m_tracks[j].m_8;
    }
    trace.warning(m085d7988, total);
    m_8->numberOfTracks(total, 0);
}
