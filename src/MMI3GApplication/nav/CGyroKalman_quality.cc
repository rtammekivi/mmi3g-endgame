/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-sqrtf */
/* asmtree-syms: __fpscr_values=0x09a61230 sqrtf=0x08049788 */
extern "C" float sqrtf(float value);

extern float g_lastScale __asm__("d_09a5f9dc");

class CGyroKalmanQuality {
public:
    void getScale(int *isChanged, float *scale, float *deviation) const __asm__("FUN_0937e778");

private:
    int m_0[15];
    float m_scaleVariance;
    int m_64[217];
    float m_scale;
};

void CGyroKalmanQuality::getScale(int *isChanged, float *scale, float *deviation) const
{
    if (g_lastScale != m_scale) {
        g_lastScale = m_scale;
        *isChanged = 1;
        *scale = m_scale * 16384;
        *deviation = sqrtf(m_scaleVariance) * 16384;
    } else {
        *isChanged = 0;
    }
}
