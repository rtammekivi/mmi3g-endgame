/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSetMode __asm__("d_09d88f8c");
extern const char formatMode[] __asm__("s_09a017e0");

class CGGRModeSelector {
public:
    void setMode(int mode) __asm__("FUN_092a6230");

private:
    int m_selector[6];
    int m_mode;
};

void CGGRModeSelector::setMode(int mode)
{
    CHBTrace trace(&traceSetMode);
    trace.info(formatMode, mode);
    m_mode = mode;
}

class CGGRMemoryStatistics {
public:
    void remove(int kind, const void *object) __asm__("FUN_08cf88e4");
};

extern CGGRMemoryStatistics memoryStatistics __asm__("d_09d0b444");

void glDeleteTextures(int count, const int *textures) __asm__("FUN_0804cbd0");

class CGGRTextureName {
public:
    void release() __asm__("FUN_092cf0cc");

private:
    int m_name;
};

void CGGRTextureName::release()
{
    if (m_name != -1) {
        memoryStatistics.remove(1, &m_name);
        glDeleteTextures(1, &m_name);
    }
}

class CGGRVertexWriter {
public:
    void addVertex(const float &x, const float &y, const float &u, const float &v) __asm__("FUN_092d9a88");

private:
    void reserve() __asm__("FUN_092d965c");
    void put(const float &value) 
    {
        float *next = m_next++;
        *next = value;
    }

    float *m_begin;
    float *m_next;
    float *m_end;
    int m_count;
};

void CGGRVertexWriter::addVertex(const float &x, const float &y, const float &u, const float &v)
{
    m_count++;
    reserve();
    put(x);
    put(y);
    put(u);
    put(v);
}
