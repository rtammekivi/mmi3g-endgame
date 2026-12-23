/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 memcpy=0x08049910 _ZN14CGGLModelColorC1Ev=0x08cf92cc _ZN7CHBListI15SGGLModelVertexEC1ERKS1_=0x092a98c0 */
#include "CHBList.h"

struct SGGLModelVector {
    SGGLModelVector() : m_x(0), m_y(0), m_z(0) {}

    float m_x;
    float m_y;
    float m_z;
};

class CGGLModelColor {
public:
    CGGLModelColor();

private:
    unsigned m_value;
};

struct SGGLModelVertex {
    SGGLModelVector m_position;
    SGGLModelVector m_normal;
    CGGLModelColor m_color;
};

template <> void hbListCopy<SGGLModelVertex>(SGGLModelVertex *to, const SGGLModelVertex *from, int count) __asm__("FUN_092a9844");
template CHBList<SGGLModelVertex>::CHBList(const CHBList<SGGLModelVertex> &other);
