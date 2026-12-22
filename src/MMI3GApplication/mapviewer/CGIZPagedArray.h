#ifndef CGIZPAGEDARRAY_H
#define CGIZPAGEDARRAY_H

class CGIZIndex {
public:
    CGIZIndex() : m_value(0) {}

private:
    int m_value;
};

class CGIZPagedArray {
public:
    CGIZIndex *at(unsigned int index) const __asm__("FUN_08d578c8");
    int set(unsigned int index, const CGIZIndex &value) __asm__("FUN_08d57b40");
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
