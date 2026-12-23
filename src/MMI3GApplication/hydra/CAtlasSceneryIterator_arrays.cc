/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: */
#include "CAtlasSceneryIterator.h"

#define READ_FIELD(readers, data, field, target, stride)                            \
    readers[(field).m_type](data, array.m_stride, (field).m_width,             \
                            reinterpret_cast<const char *>(container) + (field).m_offset, count, target, stride)

unsigned CAtlasSceneryIterator::readNormals(unsigned first, unsigned count, float (*normals)[3]) const
{
    const unsigned amount = m_object.readInt(m_object.m_container->m_normals.m_count);
    if (first >= amount)
        return 0;
    if (first + count > amount)
        count = amount - first;
    const SAtlasSceneryContainer *container = m_object.m_container;
    const SAtlasArray &array = container->m_normals;
    const SAtlasField *fields = container->m_vertexCoordinates;
    const char *data = m_object.getElement(array, first);
    float *target = *normals;
    READ_FIELD(atlasFloatArrayReaders, data, fields[0], target, sizeof *normals);
    READ_FIELD(atlasFloatArrayReaders, data, fields[1], target + 1, sizeof *normals);
    READ_FIELD(atlasFloatArrayReaders, data, fields[2], target + 2, sizeof *normals);
    return count;
}

unsigned CAtlasSceneryIterator::readTextures(unsigned first, unsigned count, float (*textures)[2]) const
{
    const unsigned amount = m_object.readInt(m_object.m_container->m_textures.m_count);
    if (first >= amount)
        return 0;
    if (first + count > amount)
        count = amount - first;
    const SAtlasSceneryContainer *container = m_object.m_container;
    const SAtlasArray &array = container->m_textures;
    const SAtlasField *fields = container->m_textureCoordinates;
    const char *data = m_object.getElement(array, first);
    float *target = *textures;
    READ_FIELD(atlasFloatArrayReaders, data, fields[0], target, sizeof *textures);
    READ_FIELD(atlasFloatArrayReaders, data, fields[1], target + 1, sizeof *textures);
    return count;
}

unsigned CAtlasSceneryIterator::readVertices(unsigned first, unsigned count, float (*vertices)[3]) const
{
    const unsigned amount = m_object.readInt(m_object.m_container->m_vertices.m_count);
    if (first >= amount)
        return 0;
    if (first + count > amount)
        count = amount - first;
    const SAtlasSceneryContainer *container = m_object.m_container;
    const SAtlasArray &array = container->m_vertices;
    const SAtlasField *fields = container->m_normalCoordinates;
    const char *data = m_object.getElement(array, first);
    float *target = *vertices;
    READ_FIELD(atlasFloatArrayReaders, data, fields[0], target, sizeof *vertices);
    READ_FIELD(atlasFloatArrayReaders, data, fields[1], target + 1, sizeof *vertices);
    READ_FIELD(atlasFloatArrayReaders, data, fields[2], target + 2, sizeof *vertices);
    return count;
}

unsigned CAtlasSceneryIterator::readColors(unsigned first, unsigned count, unsigned char (*colors)[4]) const
{
    const unsigned amount = m_object.readInt(m_object.m_container->m_colors.m_count);
    if (first >= amount)
        return 0;
    if (first + count > amount)
        count = amount - first;
    const SAtlasSceneryContainer *container = m_object.m_container;
    const SAtlasArray &array = container->m_colors;
    const SAtlasField *fields = container->m_color;
    const char *data = m_object.getElement(array, first);
    unsigned char *target = *colors;
    READ_FIELD(atlasByteArrayReaders, data, fields[0], target, sizeof *colors);
    READ_FIELD(atlasByteArrayReaders, data, fields[1], target + 1, sizeof *colors);
    READ_FIELD(atlasByteArrayReaders, data, fields[2], target + 2, sizeof *colors);
    READ_FIELD(atlasByteArrayReaders, data, fields[3], target + 3, sizeof *colors);
    return count;
}
