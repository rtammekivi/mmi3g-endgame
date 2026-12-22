/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int hbThreadId() __asm__("FUN_08083014");
void **hbThreadSlot(int key) __asm__("FUN_08080f34");
void hbRunComponentHook(const int &id) __asm__("FUN_0806ff70");
const char *const &hbComponentName(const int &id) __asm__("FUN_08074a88");
const char *const *hbLoaderProcessName() __asm__("FUN_08073e68");

extern const CHBTraceInfo traceComponentId __asm__("d_09a6b4a0");
extern const char textComponentChanged[] __asm__("s_093d5174");
extern const char textComponentRejected[] __asm__("s_093d5198");

class CHBComponentIdLocal {
public:
    int get() const { return *(int *)hbThreadSlot(m_key); }
    void assign(const int &id) __asm__("FUN_08063b48");
    void set(const int &id) __asm__("FUN_080754ac");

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
