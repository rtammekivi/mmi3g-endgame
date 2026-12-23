#ifndef CGRAIZLISTS_H
#define CGRAIZLISTS_H

struct CGraIZVector {
    CGraIZVector() __asm__("FUN_08f303e2");
    unsigned short flags() const __asm__("FUN_08f30414");
    int direction() const __asm__("FUN_08f2dbf0");

    enum { None = 0xffff };

    int hasFlag(int flag) const { return (m_flags & flag) != 0; }
    void setFlag(int flag) { m_flags |= flag; }
    void clearFlag(int flag) { m_flags &= ~flag; }
    void setDirection(int isReverse) { m_flags = isReverse ? m_flags | 1 : m_flags & ~1; }

    int m_way;
    int m_length;
    int m_id;
    unsigned short m_from;
    unsigned short m_to;
    unsigned short m_fromNext;
    unsigned short m_toNext;
    unsigned short m_flags;
    unsigned short m_next;
};

inline int flagsOf(int way, int mask)
{
    return way & mask;
}

class CGraIZVectorList {
public:
    CGraIZVectorList(unsigned int capacity, unsigned int buckets) __asm__("FUN_08f32738");
    unsigned int hash(unsigned int id) const __asm__("FUN_08f32710");
    int create() __asm__("FUN_08f32758");
    void clear() __asm__("FUN_08f327a4");
    int add(const CGraIZVector *vector) __asm__("FUN_08f327cc");
    CGraIZVector *find(unsigned int id) const __asm__("FUN_08f328c8");
    CGraIZVector *findIndex(unsigned int id, int *index) const __asm__("FUN_08f3291c");
    CGraIZVector *findNext(const CGraIZVector *vector) const __asm__("FUN_08f3298c");
    CGraIZVector *items() const __asm__("FUN_08f329e0");
    unsigned int count() const __asm__("FUN_08f329f0");
    CGraIZVector *vector(unsigned int index) const __asm__("FUN_08f30428");
    unsigned short indexOf(const CGraIZVector *vector) const { return vector - m_items; }
    const unsigned short *sent(unsigned short *count) const __asm__("FUN_08f32a00");
    unsigned short sentCount() const { return m_sentCount; }
    unsigned short room() const { return m_count < m_capacity ? m_capacity - m_count : 0; }

private:
    CGraIZVector *at(const unsigned short &index) const
    {
        if (index == CGraIZVector::None)
            return 0;
        return m_items + index;
    }

    CGraIZVector *nextOf(const CGraIZVector *vector) const { return at(vector->m_next); }

    CGraIZVector *m_items;
    unsigned int m_capacity;
    unsigned int m_count;
    unsigned int m_buckets;
    CGraIZVector **m_table;
    unsigned short *m_sent;
    unsigned short m_sentCount;
};

struct CGraIZPoint {
    enum { None = 0xffff };

    int m_x;
    int m_y;
    signed char m_layer;
    unsigned char m_count;
    unsigned short m_vector;
    unsigned short m_next;
};

struct SGraIZPointKey {
    int m_x;
    int m_y;
    signed char m_kind;
    signed char m_layer;
};

class CGraIZPointList {
public:
    CGraIZPointList(unsigned int capacity, unsigned int buckets, unsigned int links) __asm__("FUN_08f332a0");
    unsigned int hash(int x, int y, int layer) const __asm__("FUN_08f33274");
    int create() __asm__("FUN_08f332c4");
    void clear() __asm__("FUN_08f33310");
    CGraIZPoint *allocate(unsigned int count) __asm__("FUN_08f33354");
    unsigned short link(CGraIZPoint *const point) __asm__("FUN_08f33394");
    CGraIZPoint *find(const SGraIZPointKey *key, unsigned int vector) const __asm__("FUN_08f33410");
    CGraIZPoint *find(const SGraIZPointKey *key) const __asm__("FUN_08f334e8");
    CGraIZPoint *next(const CGraIZPoint *point) const __asm__("FUN_08f33560");
    CGraIZPoint *point(unsigned int index) const __asm__("FUN_08f303ac");
    unsigned int count() const __asm__("FUN_08f2dbd0");
    CGraIZPoint *items() const __asm__("FUN_08f2dbe0");
    int indexOf(const CGraIZPoint *point) const __asm__("FUN_08f303ca");
    unsigned short *sharedVectorsOf(const CGraIZPoint *point) const { return m_links + point->m_vector; }
    unsigned short *vectorsOf(CGraIZPoint *point) const
    {
        return point->m_count == 1 ? &point->m_vector : m_links + point->m_vector;
    }

private:
    CGraIZPoint *at(unsigned short index) const
    {
        if (index == CGraIZPoint::None)
            return 0;
        return m_items + index;
    }

    CGraIZPoint *m_items;
    unsigned int m_capacity;
    unsigned int m_count;
    unsigned int m_buckets;
    CGraIZPoint **m_table;
    unsigned short *m_links;
    unsigned int m_linkCapacity;
    unsigned int m_linkCount;
    unsigned int m_linksFree;
};

class CGraIZMessageBuffer {
public:
    int reserve(unsigned int size) __asm__("FUN_08f33024");
    CGraIZMessageBuffer() __asm__("FUN_08f3300a");
    int begin(unsigned int size) __asm__("FUN_08f3309c");
    void create() __asm__("FUN_08f330d0");
    int putByte(signed char value) __asm__("FUN_08f330fc");
    int putBytes(const void *data, unsigned int size) __asm__("FUN_08f33124");
    int putShortAt(int value, unsigned int position) __asm__("FUN_08f33198");
    int position() const __asm__("FUN_08f2dc04");
    int size() const __asm__("FUN_08f33252");
    char *data() const __asm__("FUN_08f33262");
    int putShort(int value) __asm__("FUN_08f33164");
    int putLong(int value) __asm__("FUN_08f331c0");
    int putLongAt(int value, unsigned int position) __asm__("FUN_08f3320a");

private:
    char *m_data;
    unsigned int m_size;
    unsigned int m_free;
    unsigned int m_position;
};

#endif
