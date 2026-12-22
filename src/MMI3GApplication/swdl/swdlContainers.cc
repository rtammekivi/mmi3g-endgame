/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBString.h"
#include "libcImports.h"

struct CTextList {
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    void removeRange(int from, int to) __asm__("FUN_080b4860");
    int m_count;
    int m_4[3];
};

struct CSwdlTextOwner {
    void removeName(const CHBString &name) __asm__("FUN_086dc21c");
    int m_0[14];
    CTextList m_names;
};

void CSwdlTextOwner::removeName(const CHBString &name)
{
    for (signed char i = 0; i < m_names.m_count; i++) {
        if (name == m_names[i]) {
            m_names.removeRange(i, i);
            return;
        }
    }
}

struct CSwdlContainer {
    virtual void v0();
    virtual void release();
    virtual void v2();
    virtual void stop();
};

struct CSwdlContainerList {
    CSwdlContainer **at(int index) __asm__("FUN_0861e1fc");
    void clear() __asm__("FUN_086eae40");
    int m_count;
};

extern const char s_containerFile[] __asm__("s_095cecf4");

struct CSwdlContainers {
    void stopAll() __asm__("FUN_086eaecc");
    void unregister(CSwdlContainer *container) __asm__("FUN_086eae7c");
    int m_0[9];
    CSwdlContainerList m_list;
};

void CSwdlContainers::stopAll()
{
    for (int i = 0; i < m_list.m_count; i++) {
        CSwdlContainer *container = *m_list.at(i);
        if (!container)
            hbAssertFailed(242, s_containerFile);
        container->stop();
        unregister(container);
        container->release();
    }
    m_list.clear();
}
