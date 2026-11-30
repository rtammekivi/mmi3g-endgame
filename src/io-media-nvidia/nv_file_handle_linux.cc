/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 fclose=0x08045990 sync=0x08045774 _ZN19CNvFileHandleCommonC2EPKc=0x08172b40 _ZN19CNvFileHandleCommonD2Ev=0x08172ea0 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082b6f14");
extern const char nv_rc_fmt[] __asm__("s_082b6f38");
extern const char nv_rc_file[] __asm__("s_082b6f58");
#include "nv_file_handle.h"

extern "C" int fclose(FILE *fp);
extern "C" void sync(void);

__asm__(".set _ZTV11INvRefCount, 0x082a6894\n"
        ".set _ZTVN7INvFile7IHandleE, 0x082b6b30\n"
        ".set _ZTV18CNvFileHandleLinux, 0x082b6bf8\n"
        ".set _ZTT18CNvFileHandleLinux, 0x082b6d54\n"
        ".global FUN_08171e20\n.set FUN_08171e20, _ZN18CNvFileHandleLinuxC2EPKcP4FILEi\n"
        ".global FUN_08171f20\n.set FUN_08171f20, _ZN18CNvFileHandleLinuxC1EPKcP4FILEi\n"
        ".global FUN_081720c0\n.set FUN_081720c0, _ZN18CNvFileHandleLinuxD2Ev\n"
        ".global FUN_081721e0\n.set FUN_081721e0, _ZN18CNvFileHandleLinuxD1Ev\n"
        ".global FUN_081723e0\n.set FUN_081723e0, _ZN18CNvFileHandleLinuxD0Ev");

CNvFileHandleLinux::CNvFileHandleLinux(const char *path, FILE *fp, int sync)
    : CNvFileHandleCommon(path), m_open(1), m_fp(fp), m_sync(sync), m_x36(1)
{
}

CNvFileHandleLinux::~CNvFileHandleLinux()
{
    fclose(m_fp);
    if (m_sync)
        sync();
}
