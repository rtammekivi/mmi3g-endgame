#ifndef CG3DVECTOR3D_H
#define CG3DVECTOR3D_H

class CG3DVector3D {
public:
    CG3DVector3D() {}
    CG3DVector3D(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    CG3DVector3D operator-(const CG3DVector3D &other) const __asm__("FUN_093c7390");
    int isSame(const CG3DVector3D &other, float tolerance) const __asm__("FUN_093c73d4");
    CG3DVector3D operator+(const CG3DVector3D &other) const __asm__("FUN_093c746c");
    CG3DVector3D cross(const CG3DVector3D &other) const __asm__("FUN_093c74b0");
    float dot(const CG3DVector3D &other) const __asm__("FUN_093c750c");
    CG3DVector3D operator*(float factor) const __asm__("FUN_093c7548");
    CG3DVector3D operator-() const __asm__("FUN_093c7584");
    float x() const { return m_x; }
    float y() const { return m_y; }
    float z() const { return m_z; }
    float length() const __asm__("FUN_093c75c0");
    void normalize() __asm__("FUN_093c75f8");
    float operator[](unsigned index) const __asm__("FUN_093c765c");

private:
    float m_x;
    float m_y;
    float m_z;
};

#endif
