/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ed_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ed_gthr_##x()
#include <string>
#include <vector>

typedef std::basic_string<unsigned short> nv_ustr;
template<> void nv_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();

struct CNvUnicode {
    nv_ustr s;
    CNvUnicode() {}
    CNvUnicode(const CNvUnicode &o, int n = -1);
    CNvUnicode &operator=(const CNvUnicode &o);
    CNvUnicode &operator=(const char *p);
};

struct NvDrive {
    int type;
    CNvUnicode name;
    CNvUnicode path;
};

struct NvFileInfo {
    CNvUnicode name;
    CNvUnicode date;
    unsigned mtime[2];
    unsigned size[2];
    NvFileInfo() { mtime[0] = 0; mtime[1] = 0; size[0] = 0; size[1] = 0; }
};

template<> void std::vector<NvDrive>::_M_insert_aux(std::vector<NvDrive>::iterator, const NvDrive &);

__asm__(".set _ZN10CNvUnicodeC1ERKS_i, FUN_080b7040\n"
        ".set _ZN10CNvUnicodeaSERKS_, FUN_080ba480\n"
        ".set _ZN10CNvUnicodeaSEPKc, FUN_080b72e0\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, 0x083807e8\n"
        ".set _ZNSaItED1Ev, FUN_08063a36\n"
        ".set _ZNSt6vectorI7NvDriveSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_08293aa0");

struct CNvDirectory {
    static int GetFileInfo(const CNvUnicode &path, NvFileInfo &info);
};
__asm__(".set _ZN12CNvDirectory11GetFileInfoERK10CNvUnicodeR10NvFileInfo, FUN_0822af00\n"
        ".global FUN_08292340\n.set FUN_08292340, _ZN17CNvSpecialFolders10EnumDrivesERSt6vectorI7NvDriveSaIS1_EE\n"
        ".global FUN_08293a20\n.set FUN_08293a20, _Z20__gthread_mutex_lockP5_sync\n"
        ".global FUN_08293a60\n.set FUN_08293a60, _Z22__gthread_mutex_unlockP5_sync");

struct CNvSpecialFolders {
    static int EnumDrives(std::vector<NvDrive> &drives);
};

extern const char ed_windows[] __asm__("s_082c31cc");

#define NV_SUCCEEDED(r) ((r) >= 0)

int CNvSpecialFolders::EnumDrives(std::vector<NvDrive> &drives)
{
    NvDrive drive;
    NvFileInfo info;
    CNvUnicode path;
    path = ed_windows;
    int ok = NV_SUCCEEDED(CNvDirectory::GetFileInfo(path, info));
    if (__builtin_expect(ok, 1)) {
        drive.type = 1;
        drive.path = path;
        drives.push_back(drive);
        return 0;
    }
    return 0x8000000a;
}
