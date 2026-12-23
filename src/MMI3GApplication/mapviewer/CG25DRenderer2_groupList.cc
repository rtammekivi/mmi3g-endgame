/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z10hbListCopyI15CG25DGroupEntryEvPT_PKS1_i=0x0930bc44 */
extern const char fileCG25DRenderer2[] __asm__("s_09a0c034");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct CG25DGroupEntry {
    CG25DGroupEntry &operator=(const CG25DGroupEntry &other) __asm__("FUN_0930bc1c");

    int m_0[5];
};

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, fileCG25DRenderer2);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CG25DGroupEntry>(CG25DGroupEntry *dst, const CG25DGroupEntry *src, int n);
