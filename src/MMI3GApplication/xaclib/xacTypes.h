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
    short m_count;
    short m_first;
    int m_hitsLow;
    int m_hitsHigh;
    int m_missesLow;
    int m_missesHigh;
} SXacNameCache;

typedef struct {
    int m_reserved;
    short m_count;
    short m_first;
    int m_state;
    int m_hitsLow;
    int m_hitsHigh;
    int m_missesLow;
    int m_missesHigh;
} SXacVectorCache;

typedef struct {
    int m_layer;
    unsigned char m_vectorKinds;
    char m_reserved5[0x420 - 5];
    SXacGridCache m_grids;
    SXacNameCache m_names;
    char m_reserved44c[0x286c - 0x44c];
    SXacVectorCache m_vectors;
} SXacGlobals;

#endif
