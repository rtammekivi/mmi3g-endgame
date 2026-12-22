/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN14CGMapTransformC1Ev=0x08d59844 */
class CGMapTransform {
public:
    CGMapTransform();
    void scale(const double &x, const double &y) __asm__("FUN_08d597b4");
    CGMapTransform operator*(const CGMapTransform &other) const __asm__("FUN_08d5986c");

private:
    double m_values[2][3];
};

void CGMapTransform::scale(const double &x, const double &y)
{
    m_values[0][0] *= x;
    m_values[0][1] *= x;
    m_values[0][2] *= x;
    m_values[1][0] *= y;
    m_values[1][1] *= y;
    m_values[1][2] *= y;
}

CGMapTransform CGMapTransform::operator*(const CGMapTransform &other) const
{
    CGMapTransform product;
    product.m_values[0][0] = m_values[0][0] * other.m_values[0][0] + m_values[0][1] * other.m_values[1][0];
    product.m_values[0][1] = m_values[0][0] * other.m_values[0][1] + m_values[0][1] * other.m_values[1][1];
    product.m_values[0][2] = m_values[0][0] * other.m_values[0][2] + m_values[0][1] * other.m_values[1][2] + m_values[0][2];
    product.m_values[1][0] = m_values[1][0] * other.m_values[0][0] + m_values[1][1] * other.m_values[1][0];
    product.m_values[1][1] = m_values[1][0] * other.m_values[0][1] + m_values[1][1] * other.m_values[1][1];
    product.m_values[1][2] = m_values[1][0] * other.m_values[0][2] + m_values[1][1] * other.m_values[1][2] + m_values[1][2];
    return product;
}
