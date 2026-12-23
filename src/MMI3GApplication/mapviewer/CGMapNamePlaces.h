#ifndef CGMAPNAMEPLACES_H
#define CGMAPNAMEPLACES_H

struct SGMapNamePlaces {
    enum { MaxCount = 3 };

    int count() const { return m_count; }

    unsigned long long m_tiles[MaxCount];
    unsigned short m_shapes[MaxCount];
    int m_elements[MaxCount];
    unsigned m_sizes[MaxCount];
    unsigned m_distances[MaxCount];
    unsigned short m_count;
};

#endif
