#ifndef CGDRAWJOB_H
#define CGDRAWJOB_H

#pragma interface

class CGDrawObject;

struct CGDrawObjectList {
    CGDrawObject *&at(int index) __asm__("FUN_092d4900");
    void insert(int index, int n, CGDrawObject *const *objects) __asm__("FUN_092d51e0");
    void remove(int first, int last) __asm__("FUN_092d5d98");
    void resize(int n, CGDrawObject *const &fill) __asm__("FUN_09317cd0");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGDrawObject **m_data;
    CGDrawObject *m_default;
};

struct CGDrawKeyList {
    int find(const int &key) const __asm__("FUN_09336d44");
    void insert(int index, int n, const int *keys) __asm__("FUN_0933a76c");
    void remove(int first, int last) __asm__("FUN_093391b4");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

struct CGDrawObjectMap {
    CGDrawObject *take(int key) __asm__("FUN_09339214");
    CGDrawObject *put(int key, CGDrawObject *object) __asm__("FUN_0933a86c");

    CGDrawObjectList m_objects;
    CGDrawKeyList m_keys;
};

class CGDrawObjectPool {
public:
    virtual ~CGDrawObjectPool();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void release(CGDrawObject *object);
};

class CGDrawObjectQueue {
public:
    void releaseAll() __asm__("FUN_093389ec");

private:
    CGDrawObjectList m_objects;
    int m_first;
    char m_20[18];
    unsigned short m_count;
    CGDrawObjectPool *m_pool;
};

class CGDrawJobOwner {
public:
    char m_0[412];
    CGDrawObjectPool *m_pool;
    char m_416[172];
    CGDrawObjectList m_objects;
};

struct CGDrawVector {
    CGDrawVector() {}
    CGDrawVector(double x, double y) : m_x(x), m_y(y) {}
    CGDrawVector &operator=(const CGDrawVector &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    double m_x;
    double m_y;
};

struct CGDrawPoint {
    int m_x;
    int m_y;
};

class CGDrawCamera {
public:
    void project(CGDrawVector &point) const __asm__("FUN_093359b4");
};

int roundToInt(double value) __asm__("FUN_09259a98");

class CGDrawJob {
public:
    void releaseObjects() __asm__("FUN_09338e54");

private:
    int m_0[9];
    CGDrawJobOwner *m_owner;
};

class CGDrawContext {
public:
    void project(int x, int y, CGDrawVector &point) const __asm__("FUN_09336f50");
    void project(int x, int y, CGDrawPoint &point) const __asm__("FUN_09336fbc");

private:
    int m_0[9];
    CGDrawCamera *m_camera;
};

class CGDrawPen {
public:
    void setAlpha(int alpha) __asm__("FUN_09336888");

private:
    int m_color;
    float m_width;
};

void setLineAlpha(int alpha) __asm__("FUN_092b38c4");

#endif
