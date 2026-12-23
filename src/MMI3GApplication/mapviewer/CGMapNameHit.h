#ifndef CGMAPNAMEHIT_H
#define CGMAPNAMEHIT_H

#define CHBSTRING_IMPL
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CHBString.h"
#include "CGMapName.h"

struct CGMapNameHit {
    CGMapNameHit(const char *text)
        : m_type(9), m_name(text), m_street(text), m_town(text), m_country(text), m_brand(text), m_description(text), m_id(0),
          m_element(0), m_tile(0), m_44(0), m_longitude(0), m_latitude(0), m_56(0), m_60(0), m_distance(-1),
          m_area(SGMapNamePoint(0, 0), SGMapNameSize(0, 0)), m_isSelected(0)
    {
    }

    const int &type() const { return m_type; }
    int high() const { return m_56; }
    const unsigned short &element() const { return m_element; }
    const int &globalHigh() const { return m_56; }
    const int &globalLow() const { return m_60; }
    const CGMapNameRect &area() const { return m_area; }

    int m_type;
    CHBString m_name;
    CHBString m_street;
    CHBString m_town;
    CHBString m_country;
    CHBString m_brand;
    CHBString m_description;
    int m_id;
    unsigned short m_element;
    unsigned long long m_tile;
    int m_44;
    int m_longitude;
    int m_latitude;
    int m_56;
    int m_60;
    int m_distance;
    CGMapNameRect m_area;
    int m_isSelected;
};

class CGMapNameHitList {
public:
    void insert(int index, int count, const CGMapNameHit *hits) __asm__("FUN_08120480");

    void insert(int index, const CGMapNameHit &hit) __asm__("FUN_08d329bc");
    CGMapNameHit &operator[](int index) __asm__("FUN_08114348");
    int count() const { return m_count; }
    ~CGMapNameHitList();

private:
    int m_count;
    int m_capacity;
    CGMapNameHit *m_hits;
};

struct SGMapNameHits {
    void add(const CGMapNameHit &hit) { m_hits.insert(0, 1, &hit); }

    int m_0[3];
    CGMapNameHitList m_hits;
};

struct CGMapObjectSelection : SGMapNameHits {
    CGMapObjectSelection();
    CGMapObjectSelection(const CGMapObjectSelection &other);
    ~CGMapObjectSelection() {}

    int m_24[22];
    int m_kind;
    int m_language;
    unsigned short m_poiIndex;
    int m_selectedItem;
};

int distanceToRect(const SGMapNamePoint &point, const SGMapNamePoint &origin, int width, int height) __asm__("FUN_0929fbaa");

#endif
