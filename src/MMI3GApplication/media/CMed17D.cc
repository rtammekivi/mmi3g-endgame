/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface
#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

extern const CHBTraceInfo t08789c9c __asm__("d_09cf8920");
extern const char m08789c9ca[] __asm__("s_095f3e4c");
extern const char m08789c9cb[] __asm__("s_095f3ea4");
void n08789c9c(CPFolderPath *path, CHBString *name) __asm__("FUN_087882e4");
void u08789c9c(void *self, CPFolderPath *cur, CPFolderPath *path, char *extra) __asm__("FUN_08789b74");
int a08789c9c(CPFolderPath *to, CPFolderPath *from) __asm__("FUN_08780c34");

struct S08789c9c {
    int m_pad[3];
    int m_c;
};

class C08789c9c {
public:
    void setPath(CPFolderPath &path, int tag) __asm__("FUN_08789c9c");

private:
    char m_0[96];
    CPFolderPath m_path;
};

void C08789c9c::setPath(CPFolderPath &path, int tag)
{
    CHBTrace trace(&t08789c9c);
    if (path.count() <= 0) {
        trace.error(m08789c9ca, tag);
        return;
    }
    const CPFolderPath &cur = m_path;
    if (!(cur.count() > 0 && path.last().m_id == cur.last().m_id && path.count() == cur.count())) {
        CHBString name;
        n08789c9c(&path, &name);
        if (trace.isEnabled(64))
            trace.debug(m08789c9cb, name.c_str(), tag);
        u08789c9c(this, &m_path, &path, (char *)this + 200);
        a08789c9c(&m_path, &path);
        ((S08789c9c *)((char *)this + 124))->m_c = tag;
    }
}

void *c087954a8(void *out, const void *in) __asm__("FUN_087740e0");

int f087954a8(CPFolderPath *self, CPFolderPathEntry *key, void *out, int flag) __asm__("FUN_087954a8");

int f087954a8(CPFolderPath *self, CPFolderPathEntry *key, void *out, int flag)
{
    for (int i = 0; i < self->m_count; i++) {
        if (key->m_id == (*self)[i].m_id) {
            if (flag) {
                if ((*self)[i].m_contentType == 4) {
                    c087954a8(out, &(*self)[i]);
                    return 1;
                }
            } else if ((*self)[i].m_contentType != 4) {
                c087954a8(out, &(*self)[i]);
                return 1;
            }
        }
    }
    return 0;
}

extern const char s087972b8a[] __asm__("s_095fb49c");
extern const char s087972b8b[] __asm__("s_095fb498");
void f087972b8(CPFolderPath *p, CHBString *out) __asm__("FUN_087972b8");

void f087972b8(CPFolderPath *p, CHBString *out)
{
    int i = 0;
    *out = s087972b8a;
    if (i < p->m_count) {
        do {
            if (i > 1 || (i == 0 && !(*p)[0].m_name.length()))
                out->append(s087972b8b);
            out->append((*p)[i++].m_name);
        } while (i < p->m_count);
    }
}
