#ifndef CGIZPAGEDARRAY_H
#define CGIZPAGEDARRAY_H

class CGIZIndex {
public:
    CGIZIndex() : m_value(0) {}
    int isUsable(int direction) const
    {
        if (direction) {
            if ((m_value & 3u) <= 1)
                return 1;
            return 0;
        }
        return (m_value & 3) == 0 || (m_value & 3) == 2;
    }
    unsigned kind() const { return (unsigned)m_value >> 12 & 7; }

    int m_value;
};

class CGIZPagedArray {
public:
    CGIZPagedArray();
    ~CGIZPagedArray();
    CGIZIndex *at(unsigned short index) const __asm__("FUN_08d578c8");
    int set(unsigned short index, const CGIZIndex &value) __asm__("FUN_08d57b40");
    void resize(unsigned int size) __asm__("FUN_08d57a00");
    void clear() __asm__("FUN_08d57990");

private:
    enum { PageSize = 32 };

    struct Page {
        CGIZIndex m_values[PageSize];
    };

    unsigned short m_size;
    Page **m_pages;
};

#endif
