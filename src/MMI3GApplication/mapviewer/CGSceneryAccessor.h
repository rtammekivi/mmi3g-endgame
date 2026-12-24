#ifndef CGSCENERYACCESSOR_H
#define CGSCENERYACCESSOR_H

#pragma interface

struct CGSceneryLocation {
    CGSceneryLocation() : m_longitude(0), m_latitude(0), m_altitude(0) {}

    int m_longitude;
    int m_latitude;
    int m_altitude;
};

struct CGSceneryLanduse {
    unsigned char m_levels;
    int m_type;
};

struct CGSceneryBuildingInfo {
    unsigned long long m_id;
    unsigned char m_levels;
    unsigned char m_alternateLevels;
};

struct CGSceneryShapeFlags {
    int hasTextureCoordinates() const { return m_hasTextureCoordinates; }
    int hasNormals() const { return m_hasNormals; }

    unsigned char m_0 : 1;
    unsigned char m_hasTextureCoordinates : 1;
    unsigned char m_hasNormals : 1;
};

struct CGSceneryShapeFormat {
    CGSceneryShapeFlags m_flags;
    int m_4;
};

struct CGSceneryMaterialSource {
    unsigned char m_ambient[4];
    unsigned char m_diffuse[4];
    unsigned char m_specular[4];
    unsigned char m_shininess;
    int m_primitiveCount;
};

struct CGSceneryPoint;
struct CGSceneryNormal;
struct CGSceneryVertex;
struct CGSceneryTextureCoordinate;
struct CGSceneryTextureId;
struct CGSceneryPrimitive;

class CGSceneryShapeReader {
public:
    virtual ~CGSceneryShapeReader();
    virtual void release();
    virtual void getLocation(CGSceneryLocation &location);
    virtual void v4();
    virtual int nextFormat(CGSceneryShapeFormat &format);
    virtual unsigned getPoints(unsigned short first, unsigned short count, CGSceneryNormal *points);
    virtual unsigned getTextureCoordinates(unsigned short first, unsigned short count, CGSceneryTextureCoordinate *coordinates);
    virtual unsigned getNormals(unsigned short first, unsigned short count, CGSceneryVertex *normals);
    virtual void v9();
    virtual int nextTexture(CGSceneryTextureId &texture);
    virtual int nextMaterial(CGSceneryMaterialSource &material);
    virtual int getPrimitives(int first, int count, CGSceneryPrimitive *primitives);
};

class CGSceneryAccessor {
public:
    virtual ~CGSceneryAccessor();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual unsigned getBuildingCount();
    virtual void getBuilding(unsigned index, CGSceneryBuildingInfo &building);
    virtual unsigned getPartCount(unsigned index);
    virtual void v18();
    virtual int openPart(unsigned index, unsigned part, int level, CGSceneryShapeReader **reader);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned getLanduseCount();
    virtual void getLanduse(unsigned index, CGSceneryLanduse &landuse);
    virtual int openLanduse(unsigned index, int level, CGSceneryShapeReader **reader);
};

#endif
