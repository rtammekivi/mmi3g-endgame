/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN14CGDrawPolylineC1Ev=0x09271760 _ZN14CGDrawPolylineD1Ev=0x09256aac _ZN18CGDrawPolylineListC1Ev=0x09338c60 _ZN18CGDrawPolylineListD1Ev=0x09338694 _ZN17CGDrawTilePointerC1Ev=0x0925a5d0 _ZN17CGDrawTilePointerC1ERKS_=0x0925a604 _ZN17CGDrawTilePointerD1Ev=0x0925a654 _ZN9CGDrawBoxC1Ev=0x08d0b728 _ZN15SGMapLineStylesC1Ev=0x09336a00 _ZN11CGNameColorC1Effff=0x08cf9324 _ZN14CGMapLineFlagsD1Ev=0x0926a286 _ZN14CGMapLineRangeD1Ev=0x0926a294 */
#include "CGDrawJob.h"
#include "CGMapLineStyles.h"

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

void CGDrawJob::createStreetLayers(int style)
{
    if (!style)
        return;
    const SGMapLineStyles *source = m_owner->m_pool->line(style);
    int bottom = source->m_bottomLine.m_borderWidth;
    int middle = source->m_middleLine.m_borderWidth;
    int maxFirst;
    if (bottom > middle)
        maxFirst = bottom;
    else
        maxFirst = middle;
    int top = source->m_topLine.m_borderWidth;
    int width;
    if (maxFirst > top)
        width = maxFirst;
    else
        width = top;
    SGMapLineStyles styles;
    for (unsigned i = 0; i < 5; i++)
        m_owner->m_streetLayers[i] = m_owner->m_pool->allocateLine(styles);
    styles.m_middleLine.m_borderWidth = width + 12;
    styles.m_middleLine.m_colors[0] = CGNameColor(0.0f, 0.0f, 0.0f, 1.0f);
    m_owner->m_pool->setLine(m_owner->m_streetLayers[0], styles);
    styles.m_middleLine.m_borderWidth = width + 10;
    styles.m_middleLine.m_colors[0] = CGNameColor(1.0f, 0.3f, 0.0f, 1.0f);
    m_owner->m_pool->setLine(m_owner->m_streetLayers[1], styles);
    styles.m_middleLine = source->m_bottomLine;
    m_owner->m_pool->setLine(m_owner->m_streetLayers[2], styles);
    styles.m_middleLine = source->m_middleLine;
    m_owner->m_pool->setLine(m_owner->m_streetLayers[3], styles);
    styles.m_middleLine = source->m_topLine;
    m_owner->m_pool->setLine(m_owner->m_streetLayers[4], styles);
}
