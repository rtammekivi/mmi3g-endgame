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

class CGSceneryShapeReader {
public:
    virtual ~CGSceneryShapeReader();
    virtual void release();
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
