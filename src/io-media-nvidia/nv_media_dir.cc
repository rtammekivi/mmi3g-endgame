/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include -fno-cse-follow-jumps */
/* asmtree-syms: mkdir=0x08045dec lstat=0x080456b4 readlink=0x080452a0 strcpy=0x08044fb8 */
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

struct nv_uni {
    nv_uni &assign(const char *s) __asm__("FUN_080b72e0");
    nv_uni &append(const char *s) __asm__("FUN_080b7360");
};

extern const char md_media[] __asm__("d_082c314c");
extern const char md_nvidia[] __asm__("d_082c31a8");
extern const char md_nstant[] __asm__("d_082c31bc");

extern "C" int FUN_08292200(nv_uni *out, int vendor, int product)
{
    char path[1025];
    struct stat st;
    char link[1025];
    strcpy(path, "./media");
    for (;;) {
        if (lstat(path, &st) != 0) {
            mkdir(path, 0755);
            break;
        }
        if (S_ISDIR(st.st_mode))
            break;
        if (!S_ISLNK(st.st_mode))
            return 0x8000000b;
        register int (*rl)(const char *, char *, size_t) __asm__("r10") = readlink;
        int n = rl(path, link, sizeof link);
        if (n == 0)
            return 0x8000000b;
        link[n] = 0;
        strcpy(path, link);
    }
    out->assign(md_media);
    if (vendor) {
        out->append(md_nvidia);
        if (product)
            out->append(md_nstant);
    }
    return 0;
}
