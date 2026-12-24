/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZTV30CGGR25DFramebufferBackendFixed=0x09a0f0a8 */
#define POINTBUFFER_FILE ""
#include "CGGR25DFramebufferBackendFixed.h"

void CGGR25DFramebufferBackendFixed::fillTriangle(CGGRPerspectiveVertex &first, CGGRPerspectiveVertex &second, CGGRPerspectiveVertex &third)
{
    unsigned count = 3;
    int code = 0;
    transform(third);
    classify(third);
    if ((first.m_verticalCode | second.m_verticalCode | third.m_verticalCode) == 0) {
        setPolygon(first, second, third);
        project(m_polygon[0]);
        project(m_polygon[1]);
        project(m_polygon[2]);
        code |= m_polygon[0].m_horizontalCode;
        code |= m_polygon[1].m_horizontalCode;
        code |= m_polygon[2].m_horizontalCode;
        if (code) {
            count = clipPolygon(count, m_polygon, Left);
            count = clipPolygon(count, m_polygon, Right);
        }
        fillPolygon(count);
    } else {
        setPolygon(first, second, third);
        count = clipPolygon(count, m_polygon, Far);
        count = clipPolygon(count, m_polygon, Near);
        for (int i = count - 1; i != -1; i--) {
            project(m_polygon[i]);
            code |= m_polygon[i].m_horizontalCode;
        }
        if (code) {
            count = clipPolygon(count, m_polygon, Left);
            count = clipPolygon(count, m_polygon, Right);
        }
        fillPolygon(count);
    }
}
