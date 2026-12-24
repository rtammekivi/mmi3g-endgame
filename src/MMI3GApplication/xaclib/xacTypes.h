#ifndef XACTYPES_H
#define XACTYPES_H

typedef struct {
    int m_x;
    int m_y;
    unsigned char m_flags;
    unsigned char m_type;
    unsigned short m_value;
} SXacPoint;

typedef struct {
    int m_x;
    int m_y;
} SXacPos;

typedef struct {
    short m_entry;
    short m_next;
    short m_previous;
} SXacCacheLink;

typedef struct {
    SXacCacheLink m_links[4];
} SXacGridCache;

typedef struct {
    int m_age;
    short m_parts;
    short m_count;
    unsigned m_block;
    char m_texts[16][224];
    int m_types[16];
    int m_languages[16];
    unsigned m_areas[16];
    unsigned m_ownAreas[16];
    unsigned m_aliases[16];
    const unsigned char *m_linkData[16];
    short m_links[16][16];
} SXacNameBlock;

typedef struct {
    short m_count;
    short m_first;
    long long m_hits;
    long long m_misses;
    int m_current;
    int m_age;
    SXacNameBlock *m_blocks[8];
    SXacNameBlock m_defaults[2];
} SXacNameCache;

typedef struct {
    unsigned short m_layer;
    unsigned short m_block;
    char m_reserved[96];
} SXacVectorSlot;

typedef struct {
    SXacVectorSlot *m_last;
    short m_count;
    short m_first;
    int m_state;
    long long m_hits;
    long long m_misses;
    SXacVectorSlot *m_blocks[32];
    SXacVectorSlot m_defaults[1];
} SXacVectorCache;

typedef struct {
    int m_x;
    int m_y;
    short m_layer;
} SXacPlace;

typedef struct {
    SXacPlace m_places[1000];
    int m_counters[11];
} SXacPlaceCache;

typedef struct {
    short m_layer;
    int m_position;
    int m_size;
    short m_entries[10];
} SXacRegion;

typedef struct {
    short m_layer;
    int m_position;
} SXacRegionKey;

typedef struct {
    SXacRegion m_regions[10];
    SXacRegionKey m_keys[100];
    int m_count;
} SXacRegionCache;

typedef struct {
    int m_entries[50];
    int m_count;
    short m_layer;
    short m_kind;
} SXacList;

typedef struct {
    int m_layer;
    unsigned char m_vectorKinds;
    SXacList m_lists[5];
    int m_firstBlock;
    int m_lastBlock;
    SXacGridCache m_grids;
    char m_reserved[24 - sizeof(SXacGridCache)];
    SXacNameCache m_names;
    char m_reserved278c[0x286c - 0x278c];
    SXacVectorCache m_vectors;
    SXacPlaceCache m_places;
    SXacRegionCache m_regions;
} SXacGlobals;

#endif
