#ifndef CATLASSCENERYITERATOR_H
#define CATLASSCENERYITERATOR_H

#pragma interface

#include "CAtlasFields.h"

struct SAtlasPackedFields {
    SAtlasField m_normal;
    int m_vertexOffset;
    int m_16[9];
    SAtlasField m_u;
    SAtlasField m_v;
};

struct SAtlasSceneryContainer {
    int m_0[7];
    int m_elementTable;
    int m_32[69];
    SAtlasField m_x;
    SAtlasField m_y;
    SAtlasField m_z;
    int m_minimum;
    int m_348[9];
    int m_maximum;
    int m_388[9];
    SAtlasField m_identifier;
    SAtlasField m_classification;
    SAtlasField m_vertexCoordinates[3];
    SAtlasField m_textureCoordinates[2];
    SAtlasField m_normalCoordinates[3];
    SAtlasField m_color[4];
    SAtlasPackedFields m_packed;
    int m_ambient;
    int m_672[12];
    int m_diffuse;
    int m_724[12];
    int m_specular;
    int m_776[15];
    SAtlasArray m_packedVertices;
    int m_reference;
    int m_860[6];
    SAtlasArray m_materials;
    SAtlasArray m_normals;
    SAtlasArray m_textures;
    SAtlasArray m_vertices;
    SAtlasArray m_colors;
    SAtlasArray m_primitives;
    int m_1004[4];
    int m_position;
    int m_1024[9];
    int m_bounds;
    int m_1064[24];
    SAtlasArray m_objects;
    int m_1180[4];
    SAtlasField m_modelKey;
    int m_1208[202];
    SAtlasField m_modelIndex;
    int m_2028[55];
    int m_placementTable;
    int m_2252[1];
    SAtlasField m_placementFlags;
    int m_2268[42];
    int m_groupTable;
    int m_2440[1];
    SAtlasField m_groupCount;
    int m_2456[4];
    SAtlasIndexArray m_lookup;
    int m_2500[2];
    int m_modelTable;
    int m_2512[1];
    SAtlasField m_modelFormat;
};

typedef CAtlasPointer<SAtlasSceneryContainer> CAtlasSceneryPointer;

struct SAtlasPosition {
    int m_x;
    int m_y;
    int m_z;
};

struct SAtlasBounds {
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
};

struct SAtlasObject {
    enum { HasVertices = 1, HasTexture = 2 };

    unsigned char m_flags;
    unsigned m_vertexCount;
};

struct SAtlasPrimitive {
    int m_container;
    unsigned long long m_identifier;
    int m_classification;
};

struct SAtlasReference;
struct SAtlasColor;

struct SAtlasMaterial {
    unsigned char m_ambient[4];
    unsigned char m_diffuse[4];
    unsigned char m_specular[4];
    unsigned char m_shininess;
    unsigned m_vertexCount;
};

struct SAtlasPackedVertex {
    unsigned char m_normal[4];
    float m_position[3];
    unsigned short m_texture[2];
};

class CSceneryIterator {
public:
    CSceneryIterator();
    virtual ~CSceneryIterator();
};

class CAtlasSceneryIterator : public CSceneryIterator {
public:
    CAtlasSceneryIterator(const SAtlasSceneryContainer *container);
    virtual ~CAtlasSceneryIterator();
    static bool create(const SAtlasSceneryContainer *container, int model, const CAtlasSceneryPointer &object,
                       CAtlasSceneryIterator *&iterator) __asm__("FUN_092473d4");
    void getPosition(SAtlasPosition &position) const __asm__("FUN_09247480");
    void getBounds(SAtlasBounds &bounds) const __asm__("FUN_09247510");
    bool nextObject(SAtlasObject &object) __asm__("FUN_092475ec");
    unsigned readNormals(unsigned first, unsigned count, float (*normals)[3]) const __asm__("FUN_092476ac");
    unsigned readTextures(unsigned first, unsigned count, float (*textures)[2]) const __asm__("FUN_09247794");
    unsigned readVertices(unsigned first, unsigned count, float (*vertices)[3]) const __asm__("FUN_0924785c");
    unsigned readColors(unsigned first, unsigned count, unsigned char (*colors)[4]) const __asm__("FUN_09247944");
    bool nextPrimitive(SAtlasPrimitive &primitive) __asm__("FUN_09247a50");
    bool nextMaterial(SAtlasMaterial &material) __asm__("FUN_09247b2c");
    unsigned readPackedVertices(unsigned first, unsigned count, SAtlasPackedVertex *vertices) const
        __asm__("FUN_09247d74");

    const SAtlasSceneryContainer *m_container;
    int m_model;
    CAtlasSceneryPointer m_scenery;
    unsigned m_objectIndex;
    CAtlasSceneryPointer m_object;
    unsigned m_primitiveIndex;
    CAtlasSceneryPointer m_primitive;
    unsigned m_materialIndex;
    CAtlasSceneryPointer m_material;
};

#endif
