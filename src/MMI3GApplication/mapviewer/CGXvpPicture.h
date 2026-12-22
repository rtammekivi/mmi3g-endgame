#ifndef CGXVPPICTURE_H
#define CGXVPPICTURE_H

#pragma interface

#include "CHBList.h"

template <> void *&CHBList<void *>::operator[](int i);
template <> void CHBList<void *>::append(void *const &item);
template <> CHBList<void *>::~CHBList();

template <class T> class CGXvpItemList : private CHBList<void *> {
public:
    CGXvpItemList();
    int count() const { return m_count; }
    T *&operator[](int i) { return reinterpret_cast<T *&>(CHBList<void *>::operator[](i)); }
    void append(T *item)
    {
        void *value = item;
        CHBList<void *>::append(value);
    }
};

struct CGXvpPoint {
    int m_x;
    int m_y;
};

struct CGXvpVertex {
    CGXvpVertex() : m_x(0), m_y(0), m_kind(0) {}
    ~CGXvpVertex() {}

    int m_x;
    int m_y;
    int m_kind;
};

class CGXvpVertexList : public CHBList<CGXvpVertex> {
public:
    void moveTo(const CGXvpPoint &point) __asm__("FUN_08d5d46c");
    void lineTo(const CGXvpPoint &point) __asm__("FUN_08d5d49c");
    void quadTo(const CGXvpPoint &control, const CGXvpPoint &point) __asm__("FUN_08d5d4cc");
    void cubicTo(const CGXvpPoint &control1, const CGXvpPoint &control2, const CGXvpPoint &point) __asm__("FUN_08d5d518");
};

class CGXvpPaint {
public:
    CGXvpPaint();
    CGXvpPaint(const CGXvpPaint &other);
    virtual ~CGXvpPaint();

    int m_kind;
    int m_color;
    char m_opacity;
};

class CGXvpNoPaint : public CGXvpPaint {
public:
    CGXvpNoPaint();
    virtual ~CGXvpNoPaint();
};

class CGXvpStyle {
public:
    CGXvpStyle();
    ~CGXvpStyle();

    CGXvpPaint m_fill;
    CGXvpPaint m_line;
    int m_lineWidth;
    int m_lineCap;
    int m_lineJoin;
    int m_miterLimit;
    int m_fillRule;
    short m_id;
};

class CGXvpPath {
public:
    CGXvpPath();
    ~CGXvpPath();
    CGXvpVertexList *vertices() __asm__("FUN_08d5de70");

    CGXvpVertexList *m_vertices;
    CGXvpStyle *m_style;
};

class CGXvpGroup {
public:
    CGXvpGroup(unsigned short id);
    ~CGXvpGroup();

    short m_id;
    CGXvpItemList<CGXvpPath> m_paths;
};

class CGXvpPicture {
public:
    CGXvpPicture();
    ~CGXvpPicture();
    CGXvpStyle *addStyle(int id) __asm__("FUN_08d5d578");
    CGXvpPath *addPath() __asm__("FUN_08d5d6ec");
    CGXvpGroup *addGroup(unsigned short id) __asm__("FUN_08d5db20");

    CGXvpItemList<CGXvpGroup> m_groups;
    CGXvpItemList<CGXvpPath> m_paths;
    CGXvpItemList<CGXvpStyle> m_styles;
};

#endif
