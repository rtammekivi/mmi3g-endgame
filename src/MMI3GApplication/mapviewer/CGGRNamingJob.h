#ifndef CGGRNAMINGJOB_H
#define CGGRNAMINGJOB_H

#pragma interface

#include "CGGRLineStyleJob.h"
#include "CGMapProjection.h"

struct CGGRNamingArea {
    CGGRNamingArea(const CGGRNamingArea &other)
        : m_x(other.m_x), m_y(other.m_y), m_width(other.m_width), m_height(other.m_height), m_viewport(other.m_viewport)
    {
    }

    int m_x;
    int m_y;
    int m_width;
    int m_height;
    CGProjectionViewport m_viewport;
};

class CGGRNamingJob : public CGGRJob {
public:
    CGGRNamingJob(int renderer, int names, int tile, const CGProjectionSize &offset, int style, int language,
        const CGGRNamingArea &area, const CGMapProjection &projection, int flags, int context);
    virtual ~CGGRNamingJob();
    virtual void execute();

private:
    int m_renderer;
    int m_names;
    int m_tile;
    CGProjectionSize m_offset;
    int m_style;
    int m_language;
    CGGRNamingArea m_area;
    CGMapProjection m_projection;
    int m_flags;
    int m_context;
};

#endif
