#ifndef CGTMCGEOMETRY_H
#define CGTMCGEOMETRY_H

#pragma interface

#include "CGTmcEvent.h"

struct CGTmcRowRange {
    CGTmcRowRange(const CGTmcRowRange &other);
    CGTmcRowRange(const unsigned short &first, const unsigned short &last);
    ~CGTmcRowRange();

    unsigned short m_first;
    unsigned short m_last;
};

struct CGTmcRowRangeList {
    CGTmcRowRangeList();
    ~CGTmcRowRangeList();
    void add(CGTmcRowRange range) __asm__("FUN_0934a3d8");
    const CGTmcRowRange &at(int index) const __asm__("FUN_0808b244");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGTmcRowRange *m_data;
    int m_default;
};

struct CGTmcRowRangeTable {
    CGTmcRowRangeTable();
    ~CGTmcRowRangeTable();
    CGTmcRowRangeList &at(int index) __asm__("FUN_0934a540");
    void resize(int n, const CGTmcRowRangeList &fill) __asm__("FUN_0934c1c0");
    const CGTmcRowRangeList &at(int index) const __asm__("FUN_0934a59c");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGTmcRowRangeList *m_data;
    int m_default[4];
};

struct CGTmcMessageCode {
    unsigned m_location : 16;
    unsigned m_subType : 3;
    unsigned m_direction : 1;
    unsigned m_country : 4;
    unsigned m_table : 6;
    unsigned short m_first;
    unsigned short m_last;
};

struct CGTmcShapePoint {
    int m_x;
    int m_y;
    int m_8[2];
};

class CGTmcGeometry {
public:
    virtual void v0();
    virtual void v1();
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
    virtual unsigned elementCount() const;
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual int firstElement(int kind, int limit) const;
    virtual int lastElement(int kind, int limit) const;
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void getElement(unsigned short segment, CGTmcStreetElement &element) const;
    virtual int hasFlag(unsigned short segment, int flag) const;
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual unsigned short getCodes(unsigned short segment, unsigned short first, unsigned short count,
                                    CGTmcMessageCode *codes) const;
};

int readPoints(const CGTmcGeometry *geometry, unsigned short segment, unsigned short first, int isReversed,
               unsigned short count, CGTmcShapePoint *points) __asm__("FUN_09246dc0");

struct CGTmcTileInfo {
    unsigned m_id;
};

class CGTmcTileSource {
public:
    virtual void v0();
    virtual void v1();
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
    virtual const CGTmcTileInfo *info() const;
};

struct CGTmcTileContent {
    CGTmcGeometry *m_geometry;
    unsigned long long m_time;
    CGTmcTileSource *m_source;
};

extern CGTmcTileContent emptyTmcTile __asm__("d_09d838a0");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char tmcDataSource[] __asm__("s_09a137d0");

class CGTmcTile {
public:
    CGTmcTileContent *operator->() const { return m_content; }
    int isValid() const
    {
        if (!m_content) {
            hbAssertFailed(527, tmcDataSource);
            return 0;
        }
        return m_content != &emptyTmcTile;
    }
    void getElement(unsigned short segment, CGTmcStreetElement &element) const
    {
        m_content->m_geometry->getElement(segment, element);
    }
    unsigned short getCodes(unsigned short segment, unsigned short first, unsigned short count, CGTmcMessageCode *codes) const
    {
        const CGTmcGeometry *geometry = m_content->m_geometry;
        return geometry->getCodes(segment, first, count, codes);
    }
    int getPoints(unsigned short segment, unsigned short first, int isReversed, unsigned short count,
                  CGTmcShapePoint *points) const
    {
        const CGTmcGeometry *geometry = m_content->m_geometry;
        return readPoints(geometry, segment, first, isReversed, count, points);
    }

private:
    CGTmcTileContent *m_content;
};

struct CGTmcTileList {
    const CGTmcTile &at(int index) const __asm__("FUN_09349f24");
    int count() const { return m_count; }

    int m_count;
};

#endif
