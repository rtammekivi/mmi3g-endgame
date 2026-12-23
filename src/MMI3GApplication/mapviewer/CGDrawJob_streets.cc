/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN14CGDrawPolylineC1Ev=0x09271760 _ZN14CGDrawPolylineD1Ev=0x09256aac _ZN18CGDrawPolylineListC1Ev=0x09338c60 _ZN18CGDrawPolylineListD1Ev=0x09338694 _ZN17CGDrawTilePointerC1Ev=0x0925a5d0 _ZN17CGDrawTilePointerC1ERKS_=0x0925a604 _ZN17CGDrawTilePointerD1Ev=0x0925a654 _ZN9CGDrawBoxC1Ev=0x08d0b728 */
#include "CGDrawJob.h"

void CGDrawJob::appendStreet(CGDrawPolylineList &lines, int index, CGDrawTilePointer content, int &style) const
{
    unsigned short element = index;
    CGDrawElement info;
    content->m_data->getElement(element, info);
    if (!style)
        style = m_owner->m_styles->m_streets.find(info)->m_line;
    if (info.m_shape == 2) {
        unsigned short count = content->m_data->pointCount(element);
        CGDrawStreetPoint *points = new CGDrawStreetPoint[count];
        const CGDrawTileData *data = content->m_data;
        readPoints(data, element, 0, 0, count, points);
        CGDrawPolyline line;
        for (int i = 0; i < count; i++)
            line.append(CGDrawPoint(points[i].m_x, points[i].m_y));
        delete[] points;
        lines.append(line);
    }
}

void CGDrawJob::drawStreets(CGDrawTileRequest *const *requests, int requestCount)
{
    releaseObjects();
    int count = m_owner->m_streets->count();
    CGDrawTilePointer content;
    CGDrawPolylineList lines;
    int style = 0;
    unsigned long long segment = (unsigned long long)-1;
    for (int i = 0; i < count; i++) {
        const CGDrawStreet &street = m_owner->m_streets->at(i);
        if (street.m_segment != segment) {
            segment = street.m_segment;
            content = findContent(segment, street.m_id, requests, requestCount);
        }
        appendStreet(lines, street.m_element, content, style);
    }
    if (style) {
        CGDrawVector position(0.0, 0.0);
        CGDrawObject *object = m_owner->m_pool->begin(1.0f, 0.0f, position, CGDrawBox(), 1, 0, 3);
        if (object) {
            m_owner->m_objects.insert(m_owner->m_objects.count(), 1, &object);
            createStreetLayers(style);
            for (unsigned layer = 0; layer < 5; layer++) {
                for (int i = 0; i < lines.count(); i++) {
                    const CGDrawPolyline &line = lines.at(i);
                    m_owner->m_pool->draw(line, m_owner->m_streetLayers[layer], 0x7fffffff);
                }
            }
            m_owner->m_pool->end();
        }
    }
}
