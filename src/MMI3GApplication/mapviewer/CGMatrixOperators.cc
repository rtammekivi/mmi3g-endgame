/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */

class CGMatrix4 {
public:
    int operator==(const CGMatrix4 &matrix) const __asm__("FUN_093c6990");

private:
    float m_values[4][4];
};

int CGMatrix4::operator==(const CGMatrix4 &matrix) const
{
    for (int column = 0; column < 4; column++)
        for (int row = 0; row < 4; row++)
            if (matrix.m_values[row][column] != m_values[row][column])
                return 0;
    return 1;
}

class CGVector3 {
public:
    CGVector3 &operator*=(float factor) __asm__("FUN_093c76ac");

private:
    float m_x;
    float m_y;
    float m_z;
};

CGVector3 &CGVector3::operator*=(float factor)
{
    m_x *= factor;
    m_y *= factor;
    m_z *= factor;
    return *this;
}
