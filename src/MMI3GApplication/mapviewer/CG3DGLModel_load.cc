/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CG3DModelStreamC1Ev=0x092ac0b4 _ZN7CHBListI15SGGLModelVertexEC1Ev=0x092a9610 _ZN7CHBListI15SGGLModelVertexED1Ev=0x092a9654 _ZN7CHBListIiEC1Ev=0x08073e7c _ZN7CHBListIiED1Ev=0x0804d504 _ZN7CHBListI13SGModelVectorEC1Ev=0x092a6180 _ZN7CHBListI13SGModelVectorED1Ev=0x092a0054 _ZN7CHBListIhEC1Ev=0x08085636 _ZN7CHBListIhED1Ev=0x0808588c _ZN18SGModelStreamColorC1Ei=0x08cf939e _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CG3DGLModel.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char modelFile[] __asm__("s_09a020dc");

template <> CHBList<SGGLModelVertex>::CHBList();
template <> CHBList<SGGLModelVertex>::~CHBList();
template <> CHBList<int>::CHBList();
template <> CHBList<int>::~CHBList();
template <> CHBList<SGModelVector>::CHBList();
template <> CHBList<SGModelVector>::~CHBList();
template <> CHBList<UInt8>::CHBList();
template <> CHBList<UInt8>::~CHBList();
template <> void CHBList<int>::resize(int count, const int &fill) __asm__("FUN_0814b1e0");
template <> void CHBList<UInt8>::resize(int count, const UInt8 &fill) __asm__("FUN_08066840");
template <> void CHBList<SGGLModelPart>::insert(int index, int count, const SGGLModelPart *values) __asm__("FUN_092ab99c");

class CG3DModelStream {
public:
    CG3DModelStream();
    void open(const char *data, int size) __asm__("FUN_092ac0e0");
    int isAtEnd() const __asm__("FUN_092ac090");

private:
    int m_position;
    CHBList<UInt8> m_bytes;
    const char *m_data;
    int m_size;
};

struct SGModelStreamColor {
    SGModelStreamColor(int color);

    int m_value;
};

CG3DModelStream &operator>>(CG3DModelStream &stream, unsigned short &value) __asm__("FUN_092a97b4");
CG3DModelStream &operator>>(CG3DModelStream &stream, unsigned &value) __asm__("FUN_092a976c");
CG3DModelStream &operator>>(CG3DModelStream &stream, SGModelVector &value) __asm__("FUN_092a9790");
CG3DModelStream &operator>>(CG3DModelStream &stream, SGModelStreamColor &value) __asm__("FUN_092a97d8");
CG3DModelStream &operator>>(CG3DModelStream &stream, CHBString &value) __asm__("FUN_092ac184");
void readList(CG3DModelStream &stream, CHBList<UInt8> &list) __asm__("FUN_092a9e28");
void readList(CG3DModelStream &stream, CHBList<int> &list) __asm__("FUN_092a9e90");
void readList(CG3DModelStream &stream, CHBList<SGModelVector> &list) __asm__("FUN_092aa0a4");
void clearPart(SGGLModelPart &part) __asm__("FUN_092a9ac0");

enum ModelChunk {
    ChunkObject = 0xa003,
    ChunkPositions,
    ChunkColors,
    ChunkAlphas,
    ChunkPart,
    ChunkIndices,
    ChunkNormals = 0xa010,
    ChunkPartEnd = 0xa012,
    ChunkColor = 0xa014
};

void CG3DGLModel::load(const char *data, int size)
{
    if (!data)
        return;
    CG3DModelStream stream;
    stream.open(data, size);
    SGGLModelPart part;
    unsigned short value = 0;
    unsigned length = 0;
    unsigned short chunk = 0;
    CHBString name;
    SGModelVector vector;
    CHBList<int> indices;
    CHBList<SGModelVector> positions;
    CHBList<SGModelVector> normals;
    CHBList<UInt8> colors;
    CHBList<UInt8> alphas;
    SGModelStreamColor color(-1);
    stream >> length;
    stream >> value;
    stream >> length;
    while (!stream.isAtEnd()) {
        stream >> chunk;
        stream >> value;
        stream >> length;
        switch (chunk) {
        case ChunkObject:
            stream >> length;
            stream >> name;
            stream >> vector;
            stream >> vector;
            stream >> vector;
            break;
        case ChunkPositions:
            positions.resize(0, SGModelVector(0, 0, 0));
            readList(stream, positions);
            break;
        case ChunkColors:
            colors.resize(0, 0);
            readList(stream, colors);
            break;
        case ChunkAlphas:
            alphas.resize(0, 0);
            readList(stream, alphas);
            break;
        case ChunkPart:
            clearPart(part);
            stream >> value;
            stream >> value;
            stream >> value;
            stream >> value;
            stream >> value;
            if (value != 4)
                hbAssertFailed(448, modelFile);
            break;
        case ChunkIndices:
            indices.resize(0, 0);
            readList(stream, indices);
            break;
        case ChunkNormals:
            normals.resize(0, SGModelVector(0, 0, 0));
            readList(stream, normals);
            break;
        case ChunkColor:
            stream >> color;
            break;
        case ChunkPartEnd:
            fillPart(part, indices, positions, normals, colors, alphas, reinterpret_cast<const SGModelColor &>(color));
            m_parts.insert(m_parts.m_count, 1, &part);
            break;
        }
    }
}
