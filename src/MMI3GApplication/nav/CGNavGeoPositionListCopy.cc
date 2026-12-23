/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z10hbListCopyI15CNavGeoPositionEvPT_PKS1_i=0x08da7e10 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileNavDCHelper[] __asm__("s_0984dbc4");

class CNavGeoPosition {
public:
    CNavGeoPosition &operator=(const CNavGeoPosition &other) __asm__("FUN_08340678");

private:
    int m_longitude;
    int m_latitude;
};

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileNavDCHelper);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CNavGeoPosition>(CNavGeoPosition *dst, const CNavGeoPosition *src, int n);
