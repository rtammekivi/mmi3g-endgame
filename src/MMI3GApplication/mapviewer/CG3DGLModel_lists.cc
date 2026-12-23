/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN14CGGLModelColorC1Ev=0x08cf92cc _ZN7CHBListI15SGGLModelVertexE7reserveEi=0x092a9974 _ZN7CHBListI15SGGLModelVertexEC1ERKS1_=0x092a98c0 _ZN7CHBListI15SGGLModelVertexE6removeEii=0x092a9efc _Z10hbListCopyI13SGGLModelPartEvPT_PKS1_i=0x092ab908 _ZN7CHBListI13SGGLModelPartED1Ev=0x092a967c _ZN7CHBListI13SGGLModelPartEC1Ei=0x092a96e8 _ZN19CGGLModelVertexListC1Ev=0x092a9610 _ZN7CHBListI15SGGLModelVertexE6resizeEiRKS0_=0x092a9a3c _ZN19CGGLModelVertexListD1Ev=0x092a9654 _ZN7CHBListI13SGGLModelPartE6insertEiiPKS0_=0x092ab99c _ZN7CHBListI15SGGLModelVertexE6insertEiiPKS0_=0x092aa11c */
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char glModelFile[] __asm__("s_09a020dc");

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

class CGGLModelVertexList : public CHBList<SGGLModelVertex> {
public:
    CGGLModelVertexList();
    ~CGGLModelVertexList();
    CGGLModelVertexList &operator=(const CGGLModelVertexList &other) __asm__("FUN_092ab8c8");
};

struct SGGLModelPart {
    void clear() __asm__("FUN_092a9ac0");

    int m_0;
    int m_4;
    int m_8;
    CGGLModelVertexList m_vertices;
    CGGLModelVertexList m_outline;
};

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    if ((to == 0 || from == 0 || count < 0) != 0) {
        hbAssertFailed(51, glModelFile);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template <> void hbListCopy<SGGLModelVertex>(SGGLModelVertex *to, const SGGLModelVertex *from, int count) __asm__("FUN_092a9844");
template <> void CHBList<SGGLModelVertex>::resize(int count, const SGGLModelVertex &fill);
template void CHBList<SGGLModelVertex>::reserve(int count);
template void CHBList<SGGLModelVertex>::remove(int first, int last);

template void hbListCopy<SGGLModelPart>(SGGLModelPart *to, const SGGLModelPart *from, int count);
template CHBList<SGGLModelPart>::~CHBList();
template CHBList<SGGLModelPart>::CHBList(int capacity);
template void CHBList<SGGLModelPart>::insert(int index, int count, const SGGLModelPart *values);
template void CHBList<SGGLModelVertex>::insert(int index, int count, const SGGLModelVertex *values);

static inline void removeAll(CHBList<SGGLModelVertex> &list)
{
    list.resize(0, SGGLModelVertex());
}

void SGGLModelPart::clear()
{
    m_0 = 0;
    m_4 = 0;
    m_8 = 1;
    removeAll(m_vertices);
    removeAll(m_outline);
}
