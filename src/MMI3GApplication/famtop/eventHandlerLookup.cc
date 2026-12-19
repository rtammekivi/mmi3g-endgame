/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace __asm__("d_09d83528");
extern const char s8128[] __asm__("s_099e8128");
extern const char s8158[] __asm__("s_099e8158");
extern const char s819c[] __asm__("s_099e819c");
extern const char s81dc[] __asm__("s_099e81dc");
extern const char s8238[] __asm__("s_099e8238");
extern const char s8248[] __asm__("s_099e8248");
extern const char s8258[] __asm__("s_099e8258");
extern const char s82a0[] __asm__("s_099e82a0");
struct Ev {
    int kind;
    int m_4[2];
    const char **names;
    int m_16;
    const char *name;
};
class Src {
public:
    virtual void *get();
};
typedef int (*Handler)(void *ctx, int x, int e, Ev *ev);
Handler findHandler(const char *name, int which) __asm__("FUN_09229b30");
void readValue(Ev *ev, int *x) __asm__("FUN_09229784");
static inline int isNamed(int k) { return k == 2 || k == 4; }
void f09229b9c(void *self, Src *src, CHBString *msg, Ev *ev, int e) __asm__("FUN_09229b9c");
void f09229b9c(void *self, Src *src, CHBString *msg, Ev *ev, int e)
{
    CHBTrace t(&trace);
    t.info(s8128, msg->c_str());
    if (!src) {
        t.warning(s8158);
        return;
    }
    if (!ev) {
        t.warning(s819c);
        return;
    }
    void *ctx = src->get();
    if (!ctx) {
        t.warning(s81dc);
        return;
    }
    if (isNamed(ev->kind)) {
        CHBString s;
        const char *name;
        int which;
        if (ev->kind == 2) {
            name = *ev->names;
            which = 0;
            s = s8238;
        } else {
            name = ev->name;
            which = 1;
            s = s8248;
            e = 0;
        }
        if (!name)
            t.warning(s8258, s.c_str());
        else {
            int x = 0;
            Handler h = findHandler(name, which);
            if (h) {
                if (!which)
                    readValue(ev, &x);
                int r = h(ctx, x, e, ev);
                if (r)
                    t.warning(s82a0, s.c_str(), name, r);
            }
        }
    }
}
