/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGGROpenGL.h"

extern const CHBTraceInfo traceSetTransform __asm__("d_09d89800");
extern const char textUnexpectedSystem[] __asm__("s_09a071fc");

enum { MapCoordinates = 3, GlobeCoordinates = 6 };

static inline double toRadians(double degrees)
{
    return degrees * (3.14159265358979323846 / 180);
}

void CGGROpenGL::setTransform(CGGRTransform &transform, float scale, const SGGRPoint &center, float angle, int coordinateSystem)
{
    CHBTrace trace(&traceSetTransform);
    switch (coordinateSystem) {
    default:
        trace.error(textUnexpectedSystem, coordinateSystem);
    case MapCoordinates:
        transform *= scale;
        transform.translate(center);
        break;
    case GlobeCoordinates:
        float width = 0.0072f;
        float height = 1.0f / 90;
        transform.stretch(scale * width, scale * height);
        SGGRPoint position(center.x() * width, center.y() * height);
        transform.translate(position);
        break;
    }
    transform.rotate(toRadians(angle));
}
