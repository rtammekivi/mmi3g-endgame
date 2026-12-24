/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 sqrtf=0x08049788 __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CGSceneryPrimitiveTypesC1Ei=0x08085a00 _ZN23CGSceneryPrimitiveTypesD1Ev=0x080859e8 _ZN17CGSceneryMaterialC1Ev=0x0936b0c0 _ZN7CHBListI15CGSceneryNormalEC1Ev=0x0936a704 _ZN7CHBListI26CGSceneryTextureCoordinateEC1Ev=0x0936a3f8 _ZN7CHBListI15CGSceneryVertexEC1Ev=0x0936a71a _ZN17CGSceneryRangeMapC1Ev=0x0936d0e8 _ZN17CGSceneryRangeMapD1Ev=0x0936d100 _ZN7CHBListI15CGSceneryVertexED1Ev=0x0936a4ac _ZN7CHBListI26CGSceneryTextureCoordinateED1Ev=0x0936a484 _ZN7CHBListI15CGSceneryNormalED1Ev=0x0936a45c _ZN7CHBListI13CGSceneryMeshE6resizeEiRKS0_=0x0936db64 _ZN7CHBListI13CGSceneryMeshEixEi=0x0936a8ac _ZN7CHBListI15CGSceneryNormalE6resizeEiRKS0_=0x0936b7e4 _ZN7CHBListI15CGSceneryVertexE6resizeEiRKS0_=0x0936b8e4 _ZN7CHBListI26CGSceneryTextureCoordinateE6resizeEiRKS0_=0x0936b9d4 _ZN7CHBListI15CGSceneryNormalEixEi=0x0936a8e8 _ZN7CHBListI15CGSceneryVertexEixEi=0x0936a920 _ZN7CHBListI26CGSceneryTextureCoordinateEixEi=0x0936a958 _ZN19CGSceneryRangeEntryC1ERKiRK14CGSceneryRange=0x0936361c _ZN19CGSceneryRangeEntryD1Ev=0x09363636 _ZN22CGSceneryPrimitiveListC1Ev=0x0936b018 _ZN22CGSceneryPrimitiveListD1Ev=0x0936b184 _ZN23CGSceneryMaterialColorsC1ERK23CGSceneryMaterialSource=0x0936b02e _ZN11CHBMapEntryI17CGSceneryMaterialiEC1ERKS0_RKi=0x0936b454 _ZN11CHBMapEntryI17CGSceneryMaterialiED1Ev=0x0936b4c4 _ZN13CHBSortedListI19CGSceneryRangeEntry17CHBCompareEntriesIS0_14CHBCompareKeysIiEEE12insertSortedERKS0_=0x0936d838 _ZNK13CHBSortedListI19CGSceneryRangeEntry17CHBCompareEntriesIS0_14CHBCompareKeysIiEEE4findERKS0_=0x09366c0c _ZNK7CHBListI19CGSceneryRangeEntryEixEi=0x093642dc */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryTile.h"
#include "CGSceneryAccessor.h"
#include "CGSceneryMaterialIndex.h"
#include "CHBTrace.h"

extern const CHBTraceInfo elementTraceInfo __asm__("d_09d8c450");
extern const char fileName[] __asm__("s_09a1851c");
extern const char placeCommand[] __asm__("s_09a18530");
extern const char noPrimitives[] __asm__("s_09a1854c");
extern const char unknownType[] __asm__("s_09a1855c");
extern const char pointsExceeded[] __asm__("s_09a18578");
extern const char normalsExceeded[] __asm__("s_09a18598");
extern const char coordinatesExceeded[] __asm__("s_09a185b8");
extern const char lineCommand[] __asm__("s_09a185dc");

enum { Trace_Info = 8 };
enum { LineStrip = 3, Triangles = 4, TriangleStrip = 5, TriangleFan = 6 };

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" float sqrtf(float value);

extern template class CHBList<CGSceneryMesh>;
extern template class CHBList<CGSceneryNormal>;
extern template class CHBList<CGSceneryVertex>;
extern template class CHBList<CGSceneryTextureCoordinate>;
extern template class CHBMapEntry<CGSceneryMaterial, int>;

struct CGSceneryDirection {
    float m_x;
    float m_y;
    float m_z;
};

struct CGSceneryPrimitive {
    CGSceneryPrimitive() {}
    const CGSceneryVertex &normal() const { return reinterpret_cast<const CGSceneryVertex &>(m_normal); }

    unsigned char m_type;
    CGSceneryDirection m_normal;
    unsigned short m_first;
    unsigned short m_count;
};

struct CGSceneryPrimitiveList {
    CGSceneryPrimitiveList();
    ~CGSceneryPrimitiveList();
    int count() const { return m_count; }
    CGSceneryPrimitive &operator[](int index) __asm__("FUN_0936be24");
    void resize(int count, const CGSceneryPrimitive &fill) __asm__("FUN_0936c358");

    int m_count;
    int m_capacity;
    CGSceneryPrimitive *m_data;
    int m_default[5];
};

struct CGSceneryPrimitiveTypes {
    CGSceneryPrimitiveTypes(int allowsDuplicates);
    ~CGSceneryPrimitiveTypes();
    int count() const { return m_count; }
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");
    int insert(const unsigned char &type) __asm__("FUN_080861d4");

    int m_count;
    int m_4[5];
};

struct CGSceneryMaterialColors {
    CGSceneryMaterialColors(const CGSceneryMaterialSource &source);

    int m_ambient;
    int m_diffuse;
    int m_specular;
    unsigned char m_shininess;
};

struct CGSceneryTracePoint {
    CGSceneryTracePoint(int x, int y) : m_x(x), m_y(y) {}
    CGSceneryTracePoint(const CGSceneryTracePoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGSceneryTracePoint &operator=(const CGSceneryTracePoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

static inline float squareRoot(float value)
{
    return sqrtf(value);
}

static inline CGSceneryPoint &pointOf(CGSceneryNormal &point)
{
    return reinterpret_cast<CGSceneryPoint &>(point);
}

static inline CGSceneryPoint &pointOf(CGSceneryVertex &point)
{
    return reinterpret_cast<CGSceneryPoint &>(point);
}

static inline unsigned getPoints(CGSceneryShapeReader *reader, const CGSceneryPrimitive &primitive, CGSceneryNormal *points)
{
    return reader->getPoints(primitive.m_first, primitive.m_count, points);
}

static inline unsigned getNormals(CGSceneryShapeReader *reader, const CGSceneryPrimitive &primitive, CGSceneryVertex *normals)
{
    return reader->getNormals(primitive.m_first, primitive.m_count, normals);
}

static inline unsigned getTextureCoordinates(CGSceneryShapeReader *reader, const CGSceneryPrimitive &primitive,
                                             CGSceneryTextureCoordinate *coordinates)
{
    return reader->getTextureCoordinates(primitive.m_first, primitive.m_count, coordinates);
}

static inline CGSceneryShapeFlags &flagsOf(CGSceneryMaterial &material)
{
    return reinterpret_cast<CGSceneryShapeFlags &>(material.m_flags);
}

void CGSceneryTile::collectElement(int index, int kind, int landUse, float height, int level, CGSceneryShapeReader *reader,
                                   CGSceneryMeshes &meshes, CGSceneryMaterialIndex &materials, CGSceneryLocation &location,
                                   CGSceneryBox &box, CGSceneryOutlines &)
{
    CHBTrace trace(&elementTraceInfo);
    if (!reader) {
        hbAssertFailed(413, fileName);
    } else {
        reader->getLocation(location);
        if (trace.isEnabled(Trace_Info))
            trace.info(placeCommand, location.m_longitude / 100, location.m_latitude / 100);
        CGSceneryPrimitiveList primitives;
        CGSceneryTextureId texture;
        CGSceneryMaterialSource source;
        CGSceneryShapeFormat format;
        while (reader->nextFormat(format)) {
            while (reader->nextTexture(texture)) {
                while (reader->nextMaterial(source)) {
                    primitives.resize(source.m_primitiveCount, CGSceneryPrimitive());
                    int count = primitives.m_count;
                    if (count > 0) {
                        CGSceneryPrimitive *data = &primitives[0];
                        reader->getPrimitives(0, count, data);
                    } else {
                        trace.warning(noPrimitives);
                    }
                    CGSceneryPrimitiveTypes types(0);
                    for (int i = 0; i < primitives.m_count; i++)
                        types.insert(primitives[i].m_type);
                    for (int t = 0; t < types.count(); t++) {
                        int type = types.at(t);
                        int isJoined = 1;
                        switch (type) {
                        case TriangleStrip:
                            break;
                        case Triangles:
                        case TriangleFan:
                            isJoined = 0;
                            break;
                        case LineStrip:
                            isJoined = 0;
                            break;
                        default:
                            trace.error(unknownType, type);
                            continue;
                        }
                        CGSceneryMaterial material;
                        material.m_texture = texture;
                        flagsOf(material) = format.m_flags;
                        {
                            const CGSceneryMaterialColors colors(source);
                            setColor(material.m_ambient, colors.m_ambient);
                            setColor(material.m_diffuse, colors.m_diffuse);
                            setColor(material.m_specular, colors.m_specular);
                            material.m_shininess = colors.m_shininess;
                        }
                        material.m_mode = type;
                        material.m_level = level;
                        material.m_pass = kind;
                        material.m_landUse = landUse;
                        int mesh;
                        int entry = materials.indexOf(material);
                        if (entry < 0) {
                            mesh = meshes.count();
                            meshes.resize(meshes.count() + 1, CGSceneryMesh());
                            meshes[meshes.count() - 1].m_material = material;
                            materials.insert(material, mesh);
                        } else {
                            mesh = materials[entry].m_value;
                        }
                        CGSceneryMesh &target = meshes[mesh];
                        int firstPoint = target.m_normals.count();
                        for (int p = 0; p < primitives.count(); p++) {
                            const CGSceneryPrimitive &primitive = primitives[p];
                            if (primitive.m_type != type)
                                continue;
                            if (!primitive.m_count) {
                                hbAssertFailed(535, fileName);
                                continue;
                            }
                            if (target.m_normals.count() != target.m_vertices.count())
                                hbAssertFailed(537, fileName);
                            int first = target.m_normals.count() + isJoined;
                            int last = first + primitive.m_count - 1;
                            int isOdd = isJoined ? primitive.m_count & 1 : 0;
                            target.m_normals.resize(last + isJoined + isOdd + 1, CGSceneryNormal());
                            target.m_vertices.resize(last + isJoined + isOdd + 1, primitive.normal());
                            if (primitive.m_count != getPoints(reader, primitive, &target.m_normals[first]))
                                trace.error(pointsExceeded);
                            if (flagsOf(target.m_material).hasNormals()) {
                                if (primitive.m_count != getNormals(reader, primitive, &target.m_vertices[first]))
                                    trace.error(normalsExceeded);
                            }
                            if (level >= 1 && level <= 2) {
                                if ((primitive.m_normal.m_x != 0 || primitive.m_normal.m_y != 0) && height > 0) {
                                    float length = squareRoot(primitive.m_normal.m_x * primitive.m_normal.m_x
                                                         + primitive.m_normal.m_y * primitive.m_normal.m_y);
                                    for (int v = first; v <= last; v++) {
                                        if (pointOf(target.m_normals[v]).m_z == 0)
                                            pointOf(target.m_vertices[v]).m_z -= length * height;
                                    }
                                }
                            }
                            if (isJoined) {
                                target.m_normals[first - 1] = target.m_normals[first];
                                target.m_normals[last + 1] = target.m_normals[last];
                                if (isOdd)
                                    target.m_normals[last + 2] = target.m_normals[last];
                            }
                            if (flagsOf(target.m_material).hasTextureCoordinates()) {
                                target.m_textureCoordinates.resize(last + isJoined + isOdd + 1, CGSceneryTextureCoordinate());
                                if (target.m_normals.count() != target.m_textureCoordinates.count())
                                    hbAssertFailed(713, fileName);
                                if (primitive.m_count
                                    != getTextureCoordinates(reader, primitive, &target.m_textureCoordinates[first]))
                                    trace.error(coordinatesExceeded);
                            }
                        }
                        for (int v = firstPoint; v < target.m_normals.count(); v++) {
                            const CGSceneryPoint &point = pointOf(target.m_normals[v]);
                            float x = point.m_x + location.m_longitude;
                            float y = point.m_y + location.m_latitude;
                            float z = point.m_z + location.m_altitude;
                            CGSceneryDirection placed;
                            placed.m_y = y;
                            placed.m_x = x;
                            placed.m_z = z;
                            box.include(reinterpret_cast<const CGSceneryPoint &>(placed));
                        }
                        if (trace.isEnabled(Trace_Info)) {
                            CGSceneryTracePoint previous(location.m_longitude / 100, location.m_latitude / 100);
                            for (int v = firstPoint; v < target.m_normals.count(); v++) {
                                const CGSceneryPoint &point = pointOf(target.m_normals[v]);
                                CGSceneryTracePoint current(static_cast<int>((point.m_x + location.m_longitude) * 0.01f + 0.5f),
                                                            static_cast<int>((point.m_y + location.m_latitude) * 0.01f + 0.5f));
                                if (v != firstPoint)
                                    trace.info(lineCommand, previous.x(), previous.y(), current.x(), current.y());
                                previous = current;
                            }
                        }
                        int range = target.m_ranges.indexOf(index);
                        if (range < 0) {
                            CGSceneryRange added;
                            added.m_first = firstPoint + isJoined;
                            added.m_count = target.m_normals.count() - added.m_first;
                            target.m_ranges.insertSorted(CGSceneryRangeEntry(index, added));
                        } else {
                            CGSceneryRange &known = const_cast<CGSceneryRangeEntry &>(target.m_ranges.at(range)).m_value;
                            if (known.m_first + known.m_count != firstPoint)
                                hbAssertFailed(767, fileName);
                            known.m_count = target.m_normals.count() - known.m_first;
                        }
                    }
                }
            }
        }
    }
}
