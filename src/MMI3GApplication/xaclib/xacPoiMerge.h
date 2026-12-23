#ifndef XACPOIMERGE_H
#define XACPOIMERGE_H

typedef struct {
    int m_x;
    int m_y;
    int m_value;
} SXacPoiPlace;

typedef struct {
    int m_reserved0;
    unsigned short m_version;
    char m_reserved6[194];
} SXacPoiChunk;

typedef struct {
    unsigned m_kind;
    short m_group;
    SXacPoiPlace m_place;
    int m_radius;
    int m_count;
    unsigned m_name;
    int m_area;
    unsigned short m_version;
} SXacPoiSearch;

typedef struct {
    short m_group;
    char m_reserved2[10];
    unsigned m_name;
    unsigned m_poi;
    char m_text[224];
} SXacPoiMergeGroup;

typedef struct {
    SXacPoiMergeGroup m_groups[16];
    short m_best;
    short m_count;
    short m_started;
} SXacPoiMerge;

#endif
