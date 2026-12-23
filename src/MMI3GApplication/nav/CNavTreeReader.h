#ifndef CNAVTREEREADER_H
#define CNAVTREEREADER_H

struct SNavTreePosition {
    int m_offset;
    unsigned short m_child;
};

class CNavTreeStack {
public:
    void init() __asm__("FUN_08f3e914");
    void rewind() __asm__("FUN_08f3ea08");
    int current(SNavTreePosition &position) __asm__("FUN_08f3ea1a");
    int next() __asm__("FUN_08f3ea48");
    int push(const SNavTreePosition &position) __asm__("FUN_08f3ea66");
    int setTop(const SNavTreePosition &position) __asm__("FUN_08f3ea96");
    int pop() __asm__("FUN_08f3eabc");
    int clear() __asm__("FUN_08f3ead8");

    int m_depth;
    int m_size;
    SNavTreePosition m_positions[16];
};

struct SNavTreeArea {
    int overlaps(const SNavTreeArea &other) const __asm__("FUN_08f3e7ac");
    int contains(int x, int y) const __asm__("FUN_08f3e800");

    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

struct SNavTreeState {
    SNavTreeArea m_area;
    unsigned short m_valueWidth;
    unsigned short m_offsetWidth;
};

class CNavTreeVisitor {
public:
    virtual int visit(int x, int y, const unsigned char *value, int width, const unsigned char *names) = 0;
};

class CNavTreeReader {
public:
    CNavTreeReader(const unsigned char *data, int x, int y, int width, int height, CNavTreeVisitor *visitor);
    void setData(const unsigned char *data) __asm__("FUN_08f3e858");
    void init(const unsigned char *data, int x, int y, int width, int height, CNavTreeVisitor *visitor)
        __asm__("FUN_08f3e938");
    int overlaps(const SNavTreeState &state) const __asm__("FUN_08f3e7e8");
    int contains(int x, int y) const __asm__("FUN_08f3e830");
    int find() __asm__("FUN_08f3f1d4");
    int select(const SNavTreeState &state, unsigned offset) __asm__("FUN_08f3f010");
    int selectQuadrant(const SNavTreeState &parent, unsigned offset) __asm__("FUN_08f3ed48");
    int selectChild(const SNavTreeState &parent, unsigned offset) __asm__("FUN_08f3f05c");
    int selectPoint(const SNavTreeState &parent, unsigned offset) __asm__("FUN_08f3eaf8");

private:
    enum {
        OFFSET_WIDTH = 1,
        VALUE_WIDTH = 2,
        CHILD = 3
    };

    const unsigned char *m_data;
    CNavTreeVisitor *m_visitor;
    SNavTreeArea m_area;
    int m_x;
    int m_y;
    unsigned m_quadrantEnd;
    unsigned m_childEnd;
    unsigned m_pointEnd;
    int m_namesOffset;
    CNavTreeStack m_stack;
};

#endif
