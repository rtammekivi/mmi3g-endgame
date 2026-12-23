/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c */
#include "CHBTrace.h"

int hbThreadId() __asm__("FUN_08059818");
void **hbThreadSlot(int key) __asm__("FUN_080577b0");
void hbRunComponentHook(const int &id) __asm__("FUN_0805bff8");
const char *const &hbComponentName(const int &id) __asm__("FUN_0804d5c0");
const char *const *hbLoaderProcessName() __asm__("FUN_0804caf0");

extern const CHBTraceInfo traceComponentId __asm__("d_080805f4");
extern const char textComponentChanged[] __asm__("s_080768dc");
extern const char textComponentRejected[] __asm__("s_08076900");

class CHBComponentIdLocal {
public:
    int get() const { return *(int *)hbThreadSlot(m_key); }
    void assign(const int &id) __asm__("FUN_0804adf8");
    void set(const int &id) __asm__("FUN_0804dad8");

private:
    int m_0[3];
    int m_key;
};

void CHBComponentIdLocal::set(const int &id)
{
    if (hbThreadId() == 0x7fff)
        return;
    unsigned short current = get();
    unsigned short requested = id;
    bool allowed = false;
    if ((unsigned short)current == 0x7fff || (unsigned short)requested == (unsigned short)current)
        allowed = true;
    if (allowed) {
        int value = id;
        assign(value);
        hbRunComponentHook(id);
        if (&hbComponentName(id) != hbLoaderProcessName()) {
            CHBTrace trace(&traceComponentId);
            trace.info(textComponentChanged, hbComponentName(id), id);
        }
    } else {
        CHBTrace trace(&traceComponentId);
        trace.warning(textComponentRejected, hbComponentName(id));
    }
}
