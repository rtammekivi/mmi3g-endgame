#ifndef XACNAMETABLES_H
#define XACNAMETABLES_H

typedef struct {
    char *m_data;
    int m_offset;
    int m_count;
} SXacTable;

typedef struct {
    char *m_data;
    int m_offset;
    short m_count;
} SXacShortTable;

typedef struct {
    char *m_data;
    int m_offset;
    unsigned char m_count;
} SXacByteTable;

typedef struct {
    char *m_data;
    int m_offset;
} SXacBlockRef;

typedef struct {
    unsigned m_parts;
    unsigned short m_version;
    int m_type;
    short m_chunk;
    short m_part;
    short m_firstLetters;
    short m_lastLetters;
    SXacTable m_names;
    SXacTable m_tokens;
    SXacShortTable m_layers;
    SXacTable m_index;
    SXacTable m_numbers;
    SXacTable m_links;
    int m_linkSize;
    SXacTable m_groups;
    SXacByteTable m_letters;
} SXacNameTables;

typedef struct {
    unsigned m_parts;
    unsigned short m_version;
    int m_type;
    short m_chunk;
    short m_part;
    short m_firstLetters;
    short m_lastLetters;
    SXacTable m_names;
    SXacTable m_tokens;
    SXacShortTable m_layers;
    SXacTable m_index;
    SXacTable m_numbers;
    SXacTable m_links;
    int m_linkSize;
    SXacTable m_groups;
    SXacByteTable m_letters;
    SXacBlockRef m_places;
    SXacBlockRef m_parts80;
    SXacBlockRef m_parts88;
    SXacBlockRef m_parts90;
    SXacBlockRef m_parts98;
    SXacBlockRef m_streets;
    SXacBlockRef m_details;
    short m_detailSize;
    short m_detailCount;
    SXacBlockRef m_reservedB4;
    SXacBlockRef m_brands;
    short m_brandCount;
    unsigned short m_placeCount;
} SXacPoiTables;

typedef struct {
    unsigned short m_version;
    char *m_data;
    int m_count;
    int m_size;
} SXacTokenTable;

typedef struct {
    short m_chunk;
    short m_kind;
    short m_letters;
    char *m_names;
    int m_nameCount;
    char *m_index;
    int m_indexCount;
    int m_size;
} SXacPartTables;

typedef struct {
    int m_reserved0;
    short m_version;
    short m_chunk;
    char *m_index;
    int m_indexOffset;
    int m_indexCount;
    char *m_names;
    int m_nameOffset;
    int m_nameCount;
    int m_reserved20;
    short m_letters;
} SXacChunkTables;

static inline int xacHasPart(unsigned parts, int part)
{
    return parts >> part & 1;
}

#endif
