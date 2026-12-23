#ifndef CGGRLINECONTAINER_H
#define CGGRLINECONTAINER_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum { Capability_Blend = 0xbe2, Capability_LineSmooth = 0xb20 };
enum { Primitive_Lines = 1, Primitive_TriangleStrip = 5 };

class CGGLSurfaceLock {
public:
    void lock() __asm__("FUN_08d0f5f0");
    void unlock() __asm__("FUN_08d0f6b0");

private:
    int m_lock;
};

struct CGGLSurface {
    int m_0[2];
    CGGLSurfaceLock m_lock;
};

class CGGLState {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void setColor(const float *color);
    virtual void disable(unsigned capability);
    virtual void disableClientState(unsigned array);
    virtual void v7();
    virtual void v8();
    virtual void enable(unsigned capability);
    virtual void enableClientState(unsigned array);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void setDirectDrawing(int isDirect);
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void takeVertices(int *triangles, int *triangleCount, int *lines, int *lineCount, int stride);
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void setRecording(int isRecording);
};

class CGCoordinate {
public:
    CGCoordinate() {}
    CGCoordinate(const float &value) : m_value(value) {}
    CGCoordinate(const CGCoordinate &other) : m_value(other.m_value) {}
    CGCoordinate &operator=(const CGCoordinate &other)
    {
        m_value = other.m_value;
        return *this;
    }
    CGCoordinate operator*(const CGCoordinate &other) const { return CGCoordinate(m_value * other.m_value); }
    CGCoordinate operator/(const CGCoordinate &other) const { return CGCoordinate(m_value / other.m_value); }
    CGCoordinate &operator*=(const CGCoordinate &other)
    {
        m_value *= other.m_value;
        return *this;
    }
    float value() const { return m_value; }
    void setValue(float value) { m_value = value; }

private:
    float m_value;
};

struct CGGRTexturePoint {
    void set(float x, float y)
    {
        m_x.setValue(x);
        m_y.setValue(y);
    }

    CGCoordinate m_x;
    CGCoordinate m_y;
};

struct CGGRLine {
    const CGGRLine *nextThin() const { return m_nextThin; }

    int m_0;
    CGGRLine *m_next;
    CGGRLine *m_nextThin;
    int m_12;
    int m_length;
};

class CGGRLineIterator {
public:
    CGGRLineIterator(const CGGRLine *line) : m_line(line) {}
    const CGGRLine *line() const { return m_line; }
    void advance() { m_line = m_line->m_next; }

private:
    const CGGRLine *m_line;
};

class CGGRThinLineIterator {
public:
    CGGRThinLineIterator(const CGGRLine *line) : m_line(line) {}
    const CGGRLine *line() const { return m_line; }
    void advance() { m_line = m_line->m_nextThin; }

private:
    const CGGRLine *m_line;
};

class CGGRLineCaps {
public:
    CGGRLineCaps() __asm__("FUN_092d9620");
    ~CGGRLineCaps() __asm__("FUN_092d9638");
    void draw(struct CGGRLineContext *context, int shape) __asm__("FUN_092d97c4");
    void clear() __asm__("FUN_092d9990");

private:
    int m_0[4];
};

class CGGRThinLineRenderer {
public:
    void draw(const CGGRLine *line, const float *color, CGCoordinate scale, CGGLState *state) const
        __asm__("FUN_09321ed4");
};

class CGGRLineRenderer {
public:
    void addVertices(const CGGRLine *line, struct CGGRLineContext *context) __asm__("FUN_092ce280");
    void draw(const CGGRLine *line, struct CGGRLineContext *context, CGGRLineCaps &starts, CGGRLineCaps &ends)
        __asm__("FUN_092ce150");

    void drawThin(const CGGRLine *line, const float *color, CGCoordinate scale, CGGLState *state) const
    {
        m_thinLines.draw(line, color, scale, state);
    }

    int m_0[581];
    CGGRThinLineRenderer m_thinLines;
};

struct CGGRLineContext {
    void updateWidth() __asm__("FUN_092efd94");
    int isAborted() const { return *m_isAborted; }
    int isRunning() const { return *m_isAborted ^ 1; }
    int setBuffer(int buffer)
    {
        int previous = m_buffer;
        m_buffer = buffer;
        return previous;
    }
    int isSmooth() const { return m_flags & 1; }

    CGGLSurface *m_surface;
    const int *m_isAborted;
    int m_8[27];
    CGGRLineRenderer *m_renderer;
    int m_120;
    int m_isBlended;
    char m_128;
    signed char m_width;
    CGCoordinate m_scaleX;
    CGCoordinate m_scaleY;
    CGCoordinate m_scaledX;
    CGCoordinate m_scaledY;
    CGCoordinate m_pixelSize;
    float m_minimumLength;
    CGGLState *m_state;
    int m_buffer;
    int m_164[4];
    int m_flags;
    int m_isHalved;
    int m_isTextured;
    CGGRTexturePoint m_textureCorners[4];
    void *m_texture;
    CGCoordinate m_radiusX;
    CGCoordinate m_radiusY;
    int m_236[4];
    int m_index;
    int m_256[12];
    int m_lineIndex;
    int m_308;
    int m_caps;
};

struct CGGRLineRange {
    int m_first;
    int m_last;
};

class CGGRLineStyle {
public:
    int hasLines(unsigned index) const __asm__("FUN_092d2154");
    int width(int index) const __asm__("FUN_092d1d6c");
    int maximumWidth() const __asm__("FUN_092d212c");
    int indexOf(int line) const __asm__("FUN_092d1da8");
    const float (*colors() const)[8] __asm__("FUN_092d1cc0");
    void begin(CGGRLineContext *context) __asm__("FUN_092d1e74");
    void end(CGGRLineContext *context) __asm__("FUN_092d1f80");
    void apply(CGGRLineContext *context) __asm__("FUN_092d270c");
    void release(CGGRLineContext *context) __asm__("FUN_092d20c4");

    int m_0[53];
    CGGRLineRange m_range;
};

class CGGRLineTransform {
public:
    void applyScale(CGGRLineContext *context, int isEnabled) __asm__("FUN_092cfe40");
    void resetScale(CGGRLineContext *context, int isEnabled) __asm__("FUN_092cffe4");
    void push(CGGRLineContext *context) __asm__("FUN_092d002c");
    void pop(CGGRLineContext *context) __asm__("FUN_092d00ac");
};

class CGGRLineContainer {
public:
    CGGRLineContainer();
    virtual ~CGGRLineContainer();
    virtual const CGGRLineRange &range() const;
    virtual int draw(CGGRLineContext *context) __asm__("FUN_09320be0");
    virtual int isBuffered() const;
    virtual void build(CGGRLineContext *context);
    virtual void moveOffsets(int distance);
    virtual void drawLines(int index, CGGRLineContext *context) __asm__("FUN_09320c9c");
    virtual void drawThinLines(int index, CGGRLineContext &context) __asm__("FUN_09320e48");

protected:
    int m_4;
    CGGRLine *m_lines;
    int m_12;
    CGGRLine *m_thinLines;
    int m_20[3];
    CGGRLineTransform *m_transform;
    int m_36;
    CGGRLineStyle *m_style;
};

class CGGRLineContainerVBO : public CGGRLineContainer {
public:
    CGGRLineContainerVBO();
    virtual ~CGGRLineContainerVBO();
    virtual void build(CGGRLineContext *context) __asm__("FUN_093207dc");
    virtual void moveOffsets(int distance) __asm__("FUN_093206ac");
    virtual void drawLines(int index, CGGRLineContext *context) __asm__("FUN_093208dc");

private:
    void buildLines(CGGRLineContext *context, unsigned index) __asm__("FUN_09320718");
    void drawTriangles(int index) __asm__("FUN_093208bc");

    int m_firstTriangle[3];
    int m_triangleCount[3];
    int m_firstLine[3];
    int m_lineCount[3];
};

class CGGRLineContainerVBOTextured : public CGGRLineContainer {
public:
    CGGRLineContainerVBOTextured();
    virtual ~CGGRLineContainerVBOTextured();
    virtual void build(CGGRLineContext *context) __asm__("FUN_09320374");
    virtual void drawLines(int index, CGGRLineContext *context) __asm__("FUN_093204d0");

private:
    int hasTriangles() const { return m_count != 0; }
    void setTextureCorners(CGGRLineContext *context, int width) const __asm__("FUN_09320154");
    void toTexture(const CGGRTexturePoint &point, CGCoordinate &x, CGCoordinate &y) const __asm__("FUN_09320104");
    void buildLines(CGGRLineContext *context) __asm__("FUN_09320280");

    int m_width;
    int m_first;
    int m_count;
};

extern "C" void glDrawArrays(int primitive, int first, int count) __asm__("FUN_08049e50");

#endif
