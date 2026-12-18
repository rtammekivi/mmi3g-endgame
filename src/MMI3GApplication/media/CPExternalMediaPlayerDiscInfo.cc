/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t085d57c8 __asm__("d_09ce1c54");
extern const char m085d57c8[] __asm__("s_0958e168");
const char *name085d57c8(int v) __asm__("FUN_08f70480");

struct E085d57c8 {
    int m_0;
    int m_4;
};

struct L085d57c8 {
    int m_count;
    E085d57c8 &operator[](int i) __asm__("FUN_085d4a44");
};

struct I085d57c8 {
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
    virtual void discInfo(const int &type);
};

class CPExternalMediaPlayerDiscInfo {
public:
    void requestDiscInfo() __asm__("FUN_085d57c8");

private:
    int m_0;
    I085d57c8 *m_4;
    char m_8[48];
    L085d57c8 m_56;
    char m_60[28];
    unsigned char m_88;
};

void CPExternalMediaPlayerDiscInfo::requestDiscInfo()
{
    CHBTrace trace(&t085d57c8);
    int type = 0;
    unsigned char slot = m_88;
    if (slot) {
        L085d57c8 *l = &m_56;
        if (l->m_count > 0) {
            switch ((*l)[slot - 1].m_4) {
            case 2:
            case 3:
                type = 1;
                break;
            case 1:
            case 4:
            case 5:
                type = 2;
                break;
            case 6:
            case 7:
                type = 3;
                break;
            }
        }
    }
    if (trace.isEnabled(64))
        trace.debug(m085d57c8, name085d57c8(type));
    m_4->discInfo(type);
}
