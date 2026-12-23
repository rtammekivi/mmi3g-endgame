/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CGMapTransform {
public:
    void reset() __asm__("FUN_08d5975c");

private:
    double m_values[2][3];
};

void CGMapTransform::reset()
{
    m_values[0][0] = 1.0;
    m_values[0][1] = 0.0;
    m_values[0][2] = 0.0;
    m_values[1][0] = 0.0;
    m_values[1][1] = 1.0;
    m_values[1][2] = 0.0;
}
