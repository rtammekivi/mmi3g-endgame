/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char fileCGGRTileRenderer[] __asm__("s_09a06910");

class CGGRTileScale {
public:
    double scale(int axis) const __asm__("FUN_092b25a8");

private:
    double m_horizontal;
    double m_vertical;
};

double CGGRTileScale::scale(int axis) const
{
    switch (axis) {
    case 0:
        return m_horizontal;
    case 1:
        return m_vertical;
    default:
        hbAssertFailed(318, fileCGGRTileRenderer);
        return 0;
    }
}
