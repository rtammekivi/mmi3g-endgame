/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN18CGGRResetBufferJobC1EiRK14CGGRViewMatrixi=0x0932797c _ZTV18CGGRResetBufferJob=0x09a0eca0 _ZN7CGGRJobC2Ej=0x0931f7a4 _ZN7CGGRJobD2Ev=0x0931f7ec memset=0x0804b7cc */
#include "CGGRLineStyleJob.h"

extern "C" void *memset(void *to, int value, unsigned size);

struct CGGRViewMatrix {
    CGGRViewMatrix() { memset(this, 0, sizeof(*this)); }
    CGGRViewMatrix &operator=(const CGGRViewMatrix &other)
    {
        m_xx = other.m_xx;
        m_xy = other.m_xy;
        m_x = other.m_x;
        m_yx = other.m_yx;
        m_yy = other.m_yy;
        m_y = other.m_y;
        return *this;
    }

    double m_xx;
    double m_xy;
    double m_x;
    double m_yx;
    double m_yy;
    double m_y;
};

class CGGRResetBufferJob : public CGGRJob {
public:
    CGGRResetBufferJob(int renderer, const CGGRViewMatrix &view, int color);
    virtual ~CGGRResetBufferJob();
    virtual void execute();

private:
    int m_renderer;
    CGGRViewMatrix m_view;
    int m_color;
};

CGGRResetBufferJob::CGGRResetBufferJob(int renderer, const CGGRViewMatrix &view, int color)
    : CGGRJob(1), m_renderer(renderer)
{
    m_view = view;
    m_color = color;
}
