#ifndef CG25DRENDERER_H
#define CG25DRENDERER_H

#pragma interface

#include "CGGlobeRenderer.h"
#include "CGGRImageInstance.h"

extern const char fileCG25DRenderer[] __asm__("s_09a0c574");

struct SG25DSize {
    int m_width;
    int m_height;
};

struct SG25DPosition {
    int m_x;
    int m_y;
};

struct SG25DUpdateArea {
    SG25DPosition m_position;
    SG25DSize m_size;
};

struct SG25DOffset {
    SG25DOffset() : m_x(0), m_y(0) {}
    SG25DOffset &operator=(const SG25DOffset &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct SG25DInstanceGroup {
    SG25DInstanceGroup() {}
    ~SG25DInstanceGroup() {}

    CGGRImageInstanceGroup *m_group;
    SG25DOffset m_position;
    SG25DOffset m_size;
    int m_priority;
    float m_scale;
    SG25DOffset m_offset;
    int m_36;
};

class CG25DTileCache {
public:
    void setArea(const SG25DUpdateArea &area) __asm__("FUN_09324304");

private:
    int m_0[126];
};

class CG25DRenderer : public CGGlobeRendererBase, public CGGlobeListener {
public:
    void toMap(SGGlobePoint &point) const __asm__("FUN_0930d540");
    void fromMap(SGGlobePoint &point) const __asm__("FUN_0930d5a4");
    void unitsToMap(SGGlobePoint &point) const __asm__("FUN_0930d610");
    void unitsFromMap(SGGlobePoint &point) const __asm__("FUN_0930d6b4");
    void updateArea(const SG25DUpdateArea &area) __asm__("FUN_0930d76c");
    CGGRImageInstanceGroup *beginGroup(int kind) __asm__("FUN_0930c694");
    void endGroup() __asm__("FUN_09311828");
    void cycleFade(int isEnabled) __asm__("FUN_0930c528");

private:
    int m_828[668];
    CG25DTileCache m_tiles;
    CGGlobeProjection m_projection;
    int m_4008[133];
    int m_4540[14];
    SG25DInstanceGroup m_newGroup;
    CHBList<SG25DInstanceGroup> m_groups;
    int m_isAreaChanged;
    int m_fade;
};

#endif
