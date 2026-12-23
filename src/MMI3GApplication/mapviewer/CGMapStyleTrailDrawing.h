#ifndef CGMAPSTYLETRAILDRAWING_H
#define CGMAPSTYLETRAILDRAWING_H

#pragma interface
#include "CGMapStyleTrail.h"

struct SGMapTrailTileInfo {
    int m_id;
    int m_4[5];
    unsigned m_scale;
    int m_28[18];
    int m_level;
};

class CGMapTrailTileDescription {
public:
    virtual void description0();
    virtual void description1();
    virtual void description2();
    virtual void description3();
    virtual void description4();
    virtual void description5();
    virtual void description6();
    virtual void description7();
    virtual void description8();
    virtual void description9();
    virtual void description10();
    virtual void description11();
    virtual void description12();
    virtual const SGMapTrailTileInfo *info() const;
};

class CGMapTrailGeometry {
public:
    virtual void geometry0();
    virtual void geometry1();
    virtual void geometry2();
    virtual void geometry3();
    virtual void geometry4();
    virtual void geometry5();
    virtual void geometry6();
    virtual void geometry7();
    virtual void geometry8();
    virtual void geometry9();
    virtual void geometry10();
    virtual void geometry11();
    virtual void geometry12();
    virtual void geometry13();
    virtual void geometry14();
    virtual void geometry15();
    virtual void geometry16();
    virtual void geometry17();
    virtual void geometry18();
    virtual void geometry19();
    virtual void geometry20();
    virtual void geometry21();
    virtual void geometry22();
    virtual void geometry23();
    virtual void geometry24();
    virtual void geometry25();
    virtual void geometry26();
    virtual void geometry27();
    virtual void geometry28();
    virtual void geometry29();
    virtual void geometry30();
    virtual int pointCount(int shape) const;
};

struct SGMapTrailTile {
    const CGMapTrailGeometry *geometry() const { return m_geometry; }
    int level() const { return m_description->info()->m_level; }
    int id() const { return m_description->info()->m_id; }

    const CGMapTrailGeometry *m_geometry;
    unsigned long long m_tile;
    CGMapTrailTileDescription *m_description;
};

struct SGMapTrailTilePtr {
    const SGMapTrailTile *operator->() const { return m_tile; }

    SGMapTrailTile *m_tile;
};

class CGMapTrailBrunnels {
public:
    int addTrail(const SGMapTrailTilePtr &tile, int shape, int isReversed, float scale, SGMapTrailPoint *points, unsigned count,
                 int style) __asm__("FUN_092a89f8");
};

class CGMapTrailDevice {
public:
    virtual void device0();
    virtual void device1();
    virtual void device2();
    virtual void device3();
    virtual void device4();
    virtual void device5();
    virtual void device6();
    virtual void device7();
    virtual void device8();
    virtual void device9();
    virtual void device10();
    virtual void device11();
    virtual void device12();
    virtual void device13();
    virtual void device14();
    virtual void device15();
    virtual void device16();
    virtual void device17();
    virtual void drawLine(const CHBList<TGeometryPoint> &points, int style, int isClosed);
    virtual void device19();
    virtual void device20();
    virtual void device21();
    virtual void device22();
    virtual void device23();
    virtual void device24();
    virtual void device25();
    virtual void device26();
    virtual void device27();
    virtual void device28();
    virtual void device29();
    virtual void device30();
    virtual void device31();
    virtual void device32();
    virtual void device33();
    virtual void device34();
    virtual void device35();
    virtual void device36();
    virtual void device37();
    virtual void device38();
    virtual void device39();
    virtual void device40();
    virtual void device41();
    virtual void device42();
    virtual void device43();
    virtual void device44();
    virtual void device45();
    virtual void device46();
    virtual void device47();
    virtual void device48();
    virtual void device49();
    virtual void device50();
    virtual void device51();
    virtual void device52();
    virtual void device53();
    virtual void device54();
    virtual void device55();
    virtual void device56();
    virtual void device57();
    virtual void device58();
    virtual void device59();
    virtual void device60();
    virtual CGMapTrailBrunnels *brunnels();
};

struct SGMapTrailRenderer {
    int m_0[8];
    CGMapTrailDevice *m_device;
};

struct SGMapTrailCamera {
    const float &scale() const { return m_scale; }

    int m_0[7];
    float m_scale;
};

struct SGMapTrailView {
    const SGMapTrailCamera &camera() const { return m_camera; }

    int m_0[28];
    SGMapTrailCamera m_camera;
    int m_144[59];
    SGMapTrailRenderer m_renderer;
};

int readPoints(const CGMapTrailGeometry *geometry, unsigned short shape, unsigned short first, int isReversed, unsigned short count,
               SGMapTrailPoint *points) __asm__("FUN_09246dc0");

template <> TGeometryPoint &CHBList<TGeometryPoint>::operator[](int index) __asm__("FUN_09256cc8");
template <> void CHBList<TGeometryPoint>::insert(int index, int count, const TGeometryPoint *values) __asm__("FUN_09256f60");
template <> void CHBList<TGeometryPoint>::reserve(int count) __asm__("FUN_09256e54");
template <> void CHBList<TGeometryPoint>::resize(int count, const TGeometryPoint &value) __asm__("FUN_09256ee4");
extern template class CHBList<TGeometryPoint>;

class CGMapTrailPointList : public CHBList<TGeometryPoint> {
public:
    CGMapTrailPointList() {}
    CGMapTrailPointList(int capacity) : CHBList<TGeometryPoint>(capacity) {}
    void append(const TGeometryPoint &point) { insert(count(), 1, &point); }
};

#endif
