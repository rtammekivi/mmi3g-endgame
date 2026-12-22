/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */

float _FSin(float angle, unsigned quadrant) __asm__("FUN_0804a10c");

inline float cosine(float angle)
{
    return _FSin(angle, 1);
}

class CGMapProjection {
public:
    void updateLongitudeScale(int latitude) __asm__("FUN_09335ca0");

private:
    float toRadians(int latitude) __asm__("FUN_09335c60");

    char m_projection[272];
    float m_longitudeScale;
};

void CGMapProjection::updateLongitudeScale(int latitude)
{
    float radians = toRadians(latitude);
    m_longitudeScale = cosine(radians) * 20000000.0f / 12960000.0f;
}
