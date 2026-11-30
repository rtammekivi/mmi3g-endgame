/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 strlen=0x08045d20 strcpy=0x08044fb8 _Znaj=0x08044fdc _ZdaPv=0x08045984 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082b71b8");
extern const char nv_rc_fmt[] __asm__("s_082b71dc");
extern const char nv_rc_file[] __asm__("s_082b71fc");
extern "C" {
namespace std {
unsigned strlen(const char *s);
char *strcpy(char *d, const char *s);
}
}
using std::strlen;
using std::strcpy;
#include "nv_file_handle.h"

__asm__(".set _ZTV11INvRefCount, 0x082a6894\n"
        ".set _ZTVN7INvFile7IHandleE, 0x082b6b30\n"
        ".set _ZTV19CNvFileHandleCommon, 0x082b701c\n"
        ".set _ZTT19CNvFileHandleCommon, 0x082b7178\n"
        ".global FUN_08172b40\n.set FUN_08172b40, _ZN19CNvFileHandleCommonC2EPKc\n"
        ".global FUN_08172ca0\n.set FUN_08172ca0, _ZN19CNvFileHandleCommonC1EPKc\n"
        ".global FUN_08172ea0\n.set FUN_08172ea0, _ZN19CNvFileHandleCommonD2Ev\n"
        ".global FUN_08172f80\n.set FUN_08172f80, _ZN19CNvFileHandleCommonD1Ev\n"
        ".global FUN_081730c0\n.set FUN_081730c0, _ZN19CNvFileHandleCommonD0Ev");

CNvFileHandleCommon::CNvFileHandleCommon(const char *path) : m_path(0), m_swap(0), m_order(1), m_fs(nv_fs_get())
{
    unsigned len = path ? strlen(path) : 0;
    if (__builtin_expect(len != 0, 0)) {
        m_path = new char[len + 1];
        strcpy(m_path, path);
    }
    short t = 0x1234;
    if (__builtin_expect(*(char *)&t == 0x12, 0))
        m_host = 0;
    else
        m_host = 1;
    m_swap = m_order != m_host;
}

CNvFileHandleCommon::~CNvFileHandleCommon()
{
    if (m_path)
        delete[] m_path;
}
