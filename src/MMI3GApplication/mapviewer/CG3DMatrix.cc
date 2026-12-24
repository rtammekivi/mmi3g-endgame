/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-builtin-printf -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _FSin=0x0804a10c printf=0x08048fc4 _ZN9CHBStringD1Ev=0x08077774 _ZN10CG3DMatrixC1Ev=0x093c6644 _ZN10CG3DMatrixC1ERKS_=0x093c63b0 */
#include "CG3DMatrix.h"
#include "CHBString.h"

extern "C" {
void *memset(void *data, int value, unsigned size);
float _FSin(float angle, unsigned quadrant);
int printf(const char *format, ...);
}

void hbSyslog(int code, int severity, const char *format, ...) __asm__("FUN_08082e60");

extern const char textIndexError[] __asm__("s_09a2765c");
extern const char textError[] __asm__("s_09a27688");
extern const char textLine[] __asm__("s_09a276bc");

CG3DMatrix::CG3DMatrix(const CG3DMatrix &other)
{
    for (unsigned row = 0; row < 4; row++)
        for (unsigned column = 0; column < 4; column++)
            m_values[column * 4 + row] = other.m_values[column * 4 + row];
}

CG3DMatrix &CG3DMatrix::operator=(const CG3DMatrix &other)
{
    if (&other != this) {
        for (unsigned row = 0; row < 4; row++)
            for (unsigned column = 0; column < 4; column++)
                m_values[column * 4 + row] = other.m_values[column * 4 + row];
    }
    return *this;
}

static inline int isOutside(unsigned row, unsigned column)
{
    return row > 3 || column > 3;
}

void CG3DMatrix::set(unsigned row, unsigned column, float value)
{
    if (isOutside(row, column)) {
        CHBString message;
        message.format(textError, fileCG3DMatrix, 42, textIndexError);
        hbSyslog(0, 1, message.c_str());
        printf(textLine, message.c_str());
        return;
    }
    m_values[column * 4 + row] = value;
}

CG3DMatrix &CG3DMatrix::setDiagonal(float value)
{
    memset(m_values, 0, sizeof m_values);
    for (unsigned row = 0, column = 0; row < 4; row++, column++)
        m_values[column * 4 + row] = value;
    return *this;
}

void CG3DMatrix::setScale(float x, float y, float z)
{
    setDiagonal(1);
    element(0, 0) = x;
    element(1, 1) = y;
    element(2, 2) = z;
}

void CG3DMatrix::setRotationZ(float angle)
{
    setDiagonal(1);
    float cosine = _FSin(angle, 1);
    float sine = _FSin(angle, 0);
    element(0, 0) = cosine;
    element(0, 1) = -sine;
    element(1, 0) = sine;
    element(1, 1) = cosine;
}

void CG3DMatrix::setRotationX(float angle)
{
    setDiagonal(1);
    float cosine = _FSin(angle, 1);
    float sine = _FSin(angle, 0);
    element(1, 1) = cosine;
    element(1, 2) = -sine;
    element(2, 1) = sine;
    element(2, 2) = cosine;
}

CG3DMatrix CG3DMatrix::operator*(const CG3DMatrix &other) const
{
    CG3DMatrix result;
    for (unsigned row = 0; row < 4; row++)
        for (unsigned column = 0; column < 4; column++)
            result.set(row, column, at(row, 0) * other.at(0, column) + at(row, 1) * other.at(1, column) + at(row, 2) * other.at(2, column) + at(row, 3) * other.at(3, column));
    return result;
}

void CG3DMatrix::setTranslation(const CG3DVector3D &offset)
{
    setDiagonal(1);
    element(0, 3) = offset[0];
    element(1, 3) = offset[1];
    element(2, 3) = offset[2];
}

void CG3DMatrix::setFrustum(float left, float right, float bottom, float top, float near, float far)
{
    float width = right - left;
    float height = top - bottom;
    float depth = far - near;
    element(0, 0) = 2 * near / width;
    element(0, 1) = 0;
    element(0, 2) = (right + left) / width;
    element(0, 3) = 0;
    element(1, 0) = 0;
    element(1, 1) = 2 * near / height;
    element(1, 2) = (top + bottom) / height;
    element(1, 3) = 0;
    element(2, 0) = 0;
    element(2, 1) = 0;
    element(2, 2) = -(far + near) / depth;
    element(2, 3) = -2 * far * near / depth;
    element(3, 0) = 0;
    element(3, 1) = 0;
    element(3, 2) = -1;
    element(3, 3) = 0;
}

CG3DVector3D CG3DMatrix::operator*(const CG3DVector3D &vector) const
{
    float x = at(0, 0) * vector[0] + at(0, 1) * vector[1] + at(0, 2) * vector[2] + at(0, 3);
    float y = at(1, 0) * vector[0] + at(1, 1) * vector[1] + at(1, 2) * vector[2] + at(1, 3);
    float z = at(2, 0) * vector[0] + at(2, 1) * vector[1] + at(2, 2) * vector[2] + at(2, 3);
    return CG3DVector3D(x, y, z);
}

CG3DVector4D CG3DMatrix::operator*(const CG3DVector4D &vector) const
{
    CG3DVector4D result;
    for (unsigned row = 0; row < 4; row++) {
        float sum = at(row, 0) * vector[0];
        for (unsigned column = 1; column < 4; column++) {
            float factor = at(row, column);
            float next = sum + factor * vector[column];
            sum = next;
        }
        result[row] = sum;
    }
    return result;
}

static inline float determinant(float a, float b, float c, float d, float e, float f, float g, float h, float i)
{
    return a * (e * i - h * f) - d * (b * i - h * c) + g * (b * f - e * c);
}

CG3DMatrix CG3DMatrix::inverse() const
{
    CG3DMatrix result;
    result.element(0) = determinant(at(5), at(6), at(7), at(9), at(10), at(11), at(13), at(14), at(15));
    result.element(1) = -determinant(at(1), at(2), at(3), at(9), at(10), at(11), at(13), at(14), at(15));
    result.element(2) = determinant(at(1), at(2), at(3), at(5), at(6), at(7), at(13), at(14), at(15));
    result.element(3) = -determinant(at(1), at(2), at(3), at(5), at(6), at(7), at(9), at(10), at(11));
    result.element(4) = -determinant(at(4), at(6), at(7), at(8), at(10), at(11), at(12), at(14), at(15));
    result.element(5) = determinant(at(0), at(2), at(3), at(8), at(10), at(11), at(12), at(14), at(15));
    result.element(6) = -determinant(at(0), at(2), at(3), at(4), at(6), at(7), at(12), at(14), at(15));
    result.element(7) = determinant(at(0), at(2), at(3), at(4), at(6), at(7), at(8), at(10), at(11));
    result.element(8) = determinant(at(4), at(5), at(7), at(8), at(9), at(11), at(12), at(13), at(15));
    result.element(9) = -determinant(at(0), at(1), at(3), at(8), at(9), at(11), at(12), at(13), at(15));
    result.element(10) = determinant(at(0), at(1), at(3), at(4), at(5), at(7), at(12), at(13), at(15));
    result.element(11) = -determinant(at(0), at(1), at(3), at(4), at(5), at(7), at(8), at(9), at(11));
    result.element(12) = -determinant(at(4), at(5), at(6), at(8), at(9), at(10), at(12), at(13), at(14));
    result.element(13) = determinant(at(0), at(1), at(2), at(8), at(9), at(10), at(12), at(13), at(14));
    result.element(14) = -determinant(at(0), at(1), at(2), at(4), at(5), at(6), at(12), at(13), at(14));
    result.element(15) = determinant(at(0), at(1), at(2), at(4), at(5), at(6), at(8), at(9), at(10));
    float scale = at(0) * result.at(0) + at(4) * result.at(1) + at(8) * result.at(2) + at(12) * result.at(3);
    scale = 1 / scale;
    result.element(0) = result.at(0) * scale;
    result.element(1) = result.at(1) * scale;
    result.element(2) = result.at(2) * scale;
    result.element(3) = result.at(3) * scale;
    result.element(4) = result.at(4) * scale;
    result.element(5) = result.at(5) * scale;
    result.element(6) = result.at(6) * scale;
    result.element(7) = result.at(7) * scale;
    result.element(8) = result.at(8) * scale;
    result.element(9) = result.at(9) * scale;
    result.element(10) = result.at(10) * scale;
    result.element(11) = result.at(11) * scale;
    result.element(12) = result.at(12) * scale;
    result.element(13) = result.at(13) * scale;
    result.element(14) = result.at(14) * scale;
    result.element(15) = result.at(15) * scale;
    return result;
}
