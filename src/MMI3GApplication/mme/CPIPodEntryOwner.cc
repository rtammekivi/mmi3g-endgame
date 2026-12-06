/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceEntryOwner __asm__("d_09cfa1c8");
extern const char msgEntryOwnerMissing[] __asm__("s_096118a0");

class CPIPodEntryObj {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void release();
};

struct CPIPodEntryElem {
    CPIPodEntryObj *m_obj;
    char m_pad4[16];
};

struct CPIPodEntryList {
    int indexOfKey(const int &key) __asm__("FUN_087bf308");
    const CPIPodEntryElem &operator[](int i) const __asm__("FUN_087bcff0");
    void removeAt(int i) __asm__("FUN_087bf3dc");

    int m_count;
};

struct CPIPodEntryOwner {
    void remove(unsigned key) __asm__("FUN_087bf3f4");

    char m_pad0[8];
    CPIPodEntryList m_list;
};

void CPIPodEntryOwner::remove(unsigned key)
{
    CHBTrace trace(&traceEntryOwner);
    int index = m_list.indexOfKey(key);
    if (index >= 0 && index < m_list.m_count) {
        m_list[index].m_obj->release();
        m_list.removeAt(index);
    } else
        trace.warning(msgEntryOwnerMissing);
}
