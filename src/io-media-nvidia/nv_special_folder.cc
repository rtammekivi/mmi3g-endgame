/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ed_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ed_gthr_##x()
#include <bits/c++config.h>
#include <bits/gthr.h>
#define __gthread_mutex_lock sf_mutex_lock
#define __gthread_mutex_unlock sf_mutex_unlock
inline int sf_mutex_lock(pthread_mutex_t *mutex) __asm__("FUN_08293a20");
inline int sf_mutex_lock(pthread_mutex_t *mutex)
{
    if (__gthread_active_p())
        return pthread_mutex_lock(mutex);
    else
        return 0;
}
inline int sf_mutex_unlock(pthread_mutex_t *mutex) __asm__("FUN_08293a60");
inline int sf_mutex_unlock(pthread_mutex_t *mutex)
{
    if (__gthread_active_p())
        return pthread_mutex_unlock(mutex);
    else
        return 0;
}
#include <string>

typedef std::basic_string<unsigned short> nv_ustr;
template<> void nv_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();

struct CNvUnicode {
    nv_ustr s;
    CNvUnicode() {}
    CNvUnicode &operator=(const char *p);
    CNvUnicode &operator+=(const char *p);
    CNvUnicode &operator+=(const CNvUnicode &o);
};

struct NvFileInfo {
    CNvUnicode name;
    CNvUnicode date;
    unsigned mtime[2];
    unsigned size[2];
    NvFileInfo() { mtime[0] = 0; mtime[1] = 0; size[0] = 0; size[1] = 0; }
};

struct CNvDirectory {
    static int GetFileInfo(const CNvUnicode &path, NvFileInfo &info);
    static int Exists(const CNvUnicode &path, int &exists);
    static int CreateTree(const CNvUnicode &path);
};

struct CNvSpecialFolders {
    static int GetFolder(int id, CNvUnicode &name, CNvUnicode &path);
};

__asm__(".set _ZN10CNvUnicodeaSEPKc, FUN_080b72e0\n"
        ".set _ZN10CNvUnicodepLEPKc, FUN_080b7360\n"
        ".set _ZN10CNvUnicodepLERKS_, FUN_080b9a20\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, 0x083807e8\n"
        ".set _ZNSaItED1Ev, FUN_08063a36\n"
        ".set _ZN12CNvDirectory11GetFileInfoERK10CNvUnicodeR10NvFileInfo, FUN_0822af00\n"
        ".set _ZN12CNvDirectory6ExistsERK10CNvUnicodeRi, FUN_08175f80\n"
        ".set _ZN12CNvDirectory10CreateTreeERK10CNvUnicode, FUN_081747c0\n"
        ".global FUN_08291420\n.set FUN_08291420, _ZN17CNvSpecialFolders9GetFolderEiR10CNvUnicodeS1_");

extern const char sf_music[] __asm__("s_082c3120");
extern const char sf_users[] __asm__("s_082c312c");
extern const char sf_media[] __asm__("d_082c314c");
extern const char sf_content[] __asm__("s_082c3154");
extern const char sf_videos[] __asm__("s_082c3160");
extern const char sf_pictures[] __asm__("s_082c316c");
extern const char sf_tv[] __asm__("s_082c3178");
extern const char sf_radio[] __asm__("s_082c3180");
extern const char sf_shared_tv[] __asm__("s_082c318c");
extern const char sf_shared_radio[] __asm__("s_082c3198");

#define NV_FAILED(r) ((unsigned)(r) >> 31)

int CNvSpecialFolders::GetFolder(int id, CNvUnicode &name, CNvUnicode &path)
{
    switch (id) {
    case 1:
        name = sf_music;
        break;
    case 2:
        name = sf_videos;
        break;
    case 3:
        name = sf_pictures;
        break;
    case 4:
        name = sf_tv;
        break;
    case 5:
        name = sf_radio;
        break;
    case 6:
        name = sf_shared_tv;
        break;
    case 7:
        name = sf_shared_radio;
        break;
    case 0:
    default:
        return 0x8000000a;
    }
    path = sf_users;
    NvFileInfo info;
    if (NV_FAILED(CNvDirectory::GetFileInfo(path, info))) {
        path = sf_media;
        path += sf_content;
        path += name;
        int exists;
        CNvDirectory::Exists(path, exists);
        if (exists)
            return 0;
        if (NV_FAILED(CNvDirectory::CreateTree(path)))
            return 0x8000000a;
    }
    return 0;
}
