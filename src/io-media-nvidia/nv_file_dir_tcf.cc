/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZdaPv=0x08045984 _ZTV8FrDirObj=0x082b9728 */
#include <vector>
extern "C" void _ZdaPv(void *p);

struct fr_tcf_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fr_tcf_trace fr_tcf_trace_obj __asm__("d_083807ac");
extern char fr_tcf_mutex_obj __asm__("d_08380ee0");
void fr_tcf_mutex_destroy(void *m) __asm__("FUN_08165400");

void fr_tcf_trace(void) __asm__("FUN_0819d680");
void fr_tcf_trace(void)
{
    if (fr_tcf_trace_obj.buf)
        _ZdaPv(fr_tcf_trace_obj.buf);
}

void fr_tcf_mutex(void)
{
    fr_tcf_mutex_destroy(&fr_tcf_mutex_obj);
}

struct FrDirObj {
    virtual ~FrDirObj();
    int x4;
    std::vector<int> v;
    void *dev;
    int x24;
    int x28;
    unsigned size;
    unsigned start;
    unsigned pos;
    FrDirObj();
};

FrDirObj::FrDirObj() : x4(0), dev(0), x28(0), size(0), start(0), pos(0)
{
}

extern "C" void FUN_0819d720(void)
    __attribute__((alias("_ZN8FrDirObjC1Ev")));
__asm__(".set _ZTV8FrDirObj, d_082b9725 + 3");
