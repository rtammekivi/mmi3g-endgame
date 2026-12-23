/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CAtlasSceneryIterator.h"

void CAtlasSceneryIterator::getPosition(SAtlasPosition &position) const
{
    CGnTraceNull trace;
    CAtlasSceneryPointer origin;
    origin = m_scenery.getPart(m_scenery.m_container->m_position);
    position.m_x = origin.readCoordinate(origin.m_container->m_x);
    position.m_y = origin.readCoordinate(origin.m_container->m_y);
    position.m_z = origin.readCoordinate(origin.m_container->m_z);
}

void CAtlasSceneryIterator::getBounds(SAtlasBounds &bounds) const
{
    CGnTraceNull trace;
    CAtlasSceneryPointer area;
    CAtlasSceneryPointer minimum;
    CAtlasSceneryPointer maximum;
    area = m_scenery.getPart(m_scenery.m_container->m_bounds);
    minimum = area.getPart(area.m_container->m_minimum);
    maximum = area.getPart(area.m_container->m_maximum);
    bounds.m_left = minimum.readCoordinate(minimum.m_container->m_x);
    bounds.m_bottom = minimum.readCoordinate(minimum.m_container->m_y);
    bounds.m_right = maximum.readCoordinate(maximum.m_container->m_x);
    bounds.m_top = maximum.readCoordinate(maximum.m_container->m_y);
}

bool CAtlasSceneryIterator::nextObject(SAtlasObject &object)
{
    CGnTraceNull trace;
    if (m_objectIndex < m_scenery.readInt(m_scenery.m_container->m_objects.m_count)) {
        m_object = m_scenery.getItem(m_scenery.m_container->m_objects, m_objectIndex++);
        m_primitiveIndex = 0;
        object.m_flags = SAtlasObject::HasVertices;
        if (m_object.readInt(m_object.m_container->m_textures.m_count))
            object.m_flags |= SAtlasObject::HasTexture;
        object.m_vertexCount = m_object.readInt(m_object.m_container->m_normals.m_count);
        return true;
    }
    return false;
}

template <int Amount, typename Component>
inline unsigned readArray(const CAtlasSceneryPointer &object, const SAtlasArray &array, const SAtlasField *fields,
                          const AtlasArrayReader *readers, unsigned first, unsigned count, Component *target)
{
    const unsigned amount = object.readInt(array.m_count);
    if (first >= amount)
        return 0;
    if (first + count > amount)
        count = amount - first;
    const char *data = object.getElement(array, first);
    for (int i = 0; i < Amount; i++)
        readers[fields[i].m_type](data, array.m_stride, fields[i].m_width, object.field(fields[i]), count, target + i,
                                  Amount * sizeof(Component));
    return count;
}

unsigned CAtlasSceneryIterator::readNormals(unsigned first, unsigned count, float (*normals)[3]) const
{
    const unsigned amount = m_object.readInt(m_object.m_container->m_normals.m_count);
    if (first >= amount)
        return 0;
    if (first + count > amount)
        count = amount - first;
    const SAtlasSceneryContainer *container = m_object.m_container;
    const char *data = m_object.getElement(container->m_normals, first);
    float *target = *normals;
    m_object.readArray(data, container->m_normals.m_stride, atlasFloatArrayReaders, container->m_vertexCoordinates[0], count, target++, sizeof *normals);
    m_object.readArray(data, container->m_normals.m_stride, atlasFloatArrayReaders, container->m_vertexCoordinates[1], count, target++, sizeof *normals);
    m_object.readArray(data, container->m_normals.m_stride, atlasFloatArrayReaders, container->m_vertexCoordinates[2], count, target++, sizeof *normals);
    return count;
}

bool CAtlasSceneryIterator::nextPrimitive(SAtlasPrimitive &primitive)
{
    CGnTraceNull trace;
    CAtlasSceneryPointer reference;
    if (m_primitiveIndex < m_object.readInt(m_object.m_container->m_primitives.m_count)) {
        m_primitive = m_object.getItem(m_object.m_container->m_primitives, m_primitiveIndex++);
        m_materialIndex = 0;
        reference = m_primitive.getPart(m_primitive.m_container->m_reference);
        primitive.m_container = m_model;
        primitive.m_identifier = reference.readLong(reference.m_container->m_identifier);
        primitive.m_classification = reference.readShort(reference.m_container->m_classification);
        return true;
    }
    return false;
}

bool CAtlasSceneryIterator::nextMaterial(SAtlasMaterial &material)
{
    CGnTraceNull trace;
    CAtlasSceneryPointer color;
    if (m_materialIndex < m_primitive.readInt(m_primitive.m_container->m_materials.m_count)) {
        m_material = m_primitive.getItem(m_primitive.m_container->m_materials, m_materialIndex++);
        unsigned char *target = material.m_ambient;
        color = m_material.getPart(m_material.m_container->m_ambient);
        *target++ = color.readByte(color.m_container->m_color[0]);
        *target++ = color.readByte(color.m_container->m_color[1]);
        *target++ = color.readByte(color.m_container->m_color[2]);
        *target++ = color.readByte(color.m_container->m_color[3]);
        color = m_material.getPart(m_material.m_container->m_diffuse);
        *target++ = color.readByte(color.m_container->m_color[0]);
        *target++ = color.readByte(color.m_container->m_color[1]);
        *target++ = color.readByte(color.m_container->m_color[2]);
        *target++ = color.readByte(color.m_container->m_color[3]);
        color = m_material.getPart(m_material.m_container->m_specular);
        *target++ = color.readByte(color.m_container->m_color[0]);
        *target++ = color.readByte(color.m_container->m_color[1]);
        *target++ = color.readByte(color.m_container->m_color[2]);
        *target++ = color.readByte(color.m_container->m_color[3]);
        material.m_shininess = 0;
        material.m_vertexCount = m_material.readInt(m_material.m_container->m_packedVertices.m_count);
        return true;
    }
    return false;
}
