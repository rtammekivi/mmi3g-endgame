#ifndef CG3DMATRIX_H
#define CG3DMATRIX_H

#include "CG3DVector3D.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char fileCG3DMatrix[] __asm__("s_09a276ac");

class CG3DVector4D {
public:
    CG3DVector4D()
    {
        for (int i = 0; i < 4; i++)
            m_values[i] = 0;
    }
    float &operator[](unsigned index)
    {
        if (index > 3)
            hbAssertFailed(324, fileCG3DMatrix);
        return m_values[index];
    }
    float operator[](unsigned index) const
    {
        if (index > 3)
            hbAssertFailed(331, fileCG3DMatrix);
        return m_values[index];
    }

private:
    float m_values[4];
};

class CG3DMatrix {
public:
    CG3DMatrix();
    CG3DMatrix(const CG3DMatrix &other);
    CG3DMatrix &operator=(const CG3DMatrix &other) __asm__("FUN_093c63da");
    float &element(unsigned row, unsigned column) __asm__("FUN_093c6384");
    float &element(unsigned index) __asm__("FUN_093c639c");
    float at(unsigned index) const { return m_values[index]; }
    float at(unsigned row, unsigned column) const { return m_values[column * 4 + row]; }
    void set(unsigned row, unsigned column, float value) __asm__("FUN_093c640c");
    CG3DMatrix &setDiagonal(float value) __asm__("FUN_093c6494");
    void setScale(float x, float y, float z) __asm__("FUN_093c64d4");
    void setRotationZ(float angle) __asm__("FUN_093c6534");
    void setRotationX(float angle) __asm__("FUN_093c65bc");
    void setTranslation(const CG3DVector3D &offset) __asm__("FUN_093c6734");
    void setFrustum(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_093c67ac");
    CG3DMatrix operator*(const CG3DMatrix &other) const __asm__("FUN_093c6660");
    CG3DVector3D operator*(const CG3DVector3D &vector) const __asm__("FUN_093c69d4");
    CG3DVector4D operator*(const CG3DVector4D &vector) const __asm__("FUN_093c6b14");
    CG3DMatrix inverse() const __asm__("FUN_093c6bf4");

private:
    float m_values[16];
};

#endif
