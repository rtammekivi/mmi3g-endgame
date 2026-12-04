/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 fopen=0x08045930 fclose=0x08045990 fread=0x08045894 fwrite=0x08045c0c feof=0x080452f4 ferror=0x080456c0 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gc_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gc_gthr_##x()
#include <string>
#include <stdio.h>

typedef std::basic_string<unsigned short> gc_ustr;

struct CNvUnicode : gc_ustr {
    int ExtractUTF8(std::string &s) const;
};

struct IFileCopyProgressCallback {
    virtual void f0();
    virtual void f1();
    virtual void Progress(unsigned long long done);
};

struct CNvDirectory {
    static int FileDelete(const CNvUnicode &path);
    static int FileCopy(const CNvUnicode &src, const CNvUnicode &dst, IFileCopyProgressCallback *cb);
};

extern const char gc_rb[] __asm__("s_082bc9a8");
extern const char gc_wb[] __asm__("s_082bc9ac");

__asm__(".set _ZNK10CNvUnicode11ExtractUTF8ERSs, FUN_080b8820\n"
        ".set _ZN12CNvDirectory10FileDeleteERK10CNvUnicode, FUN_0822cee0\n"
        ".global FUN_0822d3a0\n.set FUN_0822d3a0, _ZN12CNvDirectory8FileCopyERK10CNvUnicodeS2_P25IFileCopyProgressCallback");

int CNvDirectory::FileCopy(const CNvUnicode &src, const CNvUnicode &dst, IFileCopyProgressCallback *cb)
{
    char buf[4096];
    FILE *in, *out;
    size_t n;
    if (cb)
        cb->Progress(0);
    std::string s;
    src.ExtractUTF8(s);
    in = fopen(s.c_str(), gc_rb);
    if (!in)
        return 0x8000000a;
    std::string d;
    dst.ExtractUTF8(d);
    out = fopen(d.c_str(), gc_wb);
    if (!out) {
        fclose(in);
        return 0x8000000a;
    }
    unsigned total = 0, last = 0;
    while (!feof(in)) {
        n = fread(buf, 1, sizeof buf, in);
        if (n) {
            fwrite(buf, 1, n, out);
            if (cb) {
                total += n;
                if (total - last > 0x800000) {
                    cb->Progress(total);
                    last = total;
                }
            }
        }
        if (ferror(in) || ferror(out)) {
            fclose(in);
            fclose(out);
            FileDelete(dst);
            return 0x8000000a;
        }
    }
    fclose(in);
    fclose(out);
    if (cb)
        cb->Progress(total);
    return 0;
}
