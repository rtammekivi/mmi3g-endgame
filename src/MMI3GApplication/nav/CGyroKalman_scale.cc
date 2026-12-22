/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */

class CGyroScale {
public:
    float degreesPerSecond() const __asm__("FUN_09375fc4");

private:
    char m_filter[928];
    float m_scale;
};

float CGyroScale::degreesPerSecond() const
{
    return m_scale * 25.0f * 180.0f / 0.159999996f / 3.14159274f;
}
