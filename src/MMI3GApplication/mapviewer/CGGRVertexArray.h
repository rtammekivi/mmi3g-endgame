#ifndef CGGRVERTEXARRAY_H
#define CGGRVERTEXARRAY_H

#pragma interface

struct SGGRDrawContext;

class CGGRTextureStart {
public:
    CGGRTextureStart(int value) : m_value(value) {}
    ~CGGRTextureStart() {}
    const float &value() const { return m_value; }

private:
    float m_value;
};

class CGGRVertexArray {
public:
    enum { VertexSize = 16, MinimumCapacity = 128 };

    void reserve() __asm__("FUN_092d965c");
    void addPoint(const float &x, const float &y, const float &z) __asm__("FUN_092d99a8");
    void addPoint(const float &x, const float &y, const float &s, const float &t) __asm__("FUN_092d9a88");
    void addVertex(const float &x, const float &y, int components) __asm__("FUN_092d9a00");
    void setPointers(int stride, const float *vertices, const SGGRDrawContext *context) const __asm__("FUN_092d9738");
    void draw(const SGGRDrawContext *context, int mode) const __asm__("FUN_092d97c4");

private:
    void put(const float &value)
    {
        float *next = m_next++;
        *next = value;
    }

    float *m_begin;
    float *m_next;
    int m_capacity;
    int m_count;
};

#endif
