/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Z13directionMaskh=0x08d05054 _ZNK7CHBListI10CGLaneDataEixEi=0x080c1678 __movstrSI12_i4=0x0804d180 _ZN10CGLanePathC1Ev=0x08d5ddd0 _ZN11CGLaneShapeC1Ev=0x08d5e238 _ZN11CGLaneShapeD1Ev=0x08d5e110 _ZN12CGLaneFigureC1Et=0x08d5e284 _ZN7CHBListI12CGLaneVertexE6insertEiiPKS0_=0x08d05744 _ZNK23CGMapLaneRecommendation10buildShapeEP11CGLaneShapeRK12CGLaneFigureRK13CGLaneSpacingRK13CGLaneElementi=0x08d058a0 _ZNK23CGMapLaneRecommendation10drawShapesEP14CGLaneRenderer=0x08d05b64 _ZNK23CGMapLaneRecommendation11drawElementEP14CGLaneRendererRK17CGLanePointerListI12CGLaneFigureERK13CGLaneElementRK13CGLaneSpacingi=0x08d05ad8 _ZNK7CHBListI12CGLaneVertexEixEi=0x08d055c8 */
#include "CGMapLaneRecommendation.h"
#include "CHBTrace.h"

extern const char s_0982e930[] __asm__("s_0982e930");
extern const CHBTraceInfo traceDrawShapes __asm__("d_09d0c87c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <> const CGLaneData &CHBList<CGLaneData>::operator[](int i) const;
template <> const CGLaneVertex &CHBList<CGLaneVertex>::operator[](int i) const;
template <> void CHBList<CGLaneVertex>::insert(int index, int count, const CGLaneVertex *values);

static inline void drawAt(CGLaneRenderer *renderer, const CGImage *image, int x, int y)
{
    renderer->drawImage(image, x, y);
}

static inline void appendVertex(CHBList<CGLaneVertex> &vertices, const CGLaneVertex &vertex)
{
    vertices.insert(vertices.count(), 1, &vertex);
}

void CGMapLaneRecommendation::project(CGLanePoint *point, const CGLaneSpacing &spacing) const
{
    if (spacing.m_distance) {
        int horizon = 10;
        float x = point->m_x;
        x *= 1.0f / 65536;
        float y = point->m_y;
        y *= 1.0f / 65536;
        if (m_shapeStyle)
            horizon = m_shapeStyle->m_horizon;
        float centre = spacing.m_vanishingX * (1.0f / 65536);
        float depth = spacing.m_distance;
        depth += y;
        x -= centre;
        depth -= horizon;
        point->m_x = (int)((depth * x / spacing.m_distance + centre) * 65536.0f);
    }
}

void CGMapLaneRecommendation::buildShape(CGLaneShape *shape, const CGLaneFigure &figure, const CGLaneSpacing &spacing,
                                         const CGLaneElement &element, int x) const
{
    float scaleX = element.m_width * (1.0f / 65536);
    float scaleY = element.m_height * (1.0f / 65536);
    unsigned short id = figure.m_id;
    CGLaneFigure *scaled = new CGLaneFigure(id);
    shape->m_figures.append(scaled);
    int count = figure.m_paths.count();
    for (int i = 0; i < count; i++) {
        const CGLanePath *source = figure.m_paths[i];
        if (source) {
            CGLanePath *path = new CGLanePath;
            shape->m_paths.append(path);
            path->setStyle(source->style());
            const CHBList<CGLaneVertex> &vertices = source->vertices();
            for (unsigned j = 0; j < (unsigned)vertices.count(); j++) {
                CGLaneVertex vertex = vertices[j];
                CGLanePoint point((element.m_x << 16) + x + (int)(vertex.m_x * scaleX),
                                  (element.m_y << 16) + (int)(vertex.m_y * scaleY));
                project(&point, spacing);
                int type = vertex.m_type;
                switch (type) {
                case 2:
                    appendVertex(path->vertices(), CGLaneVertex(point.m_x, point.m_y, type));
                    break;
                case 1:
                    appendVertex(path->vertices(), CGLaneVertex(point.m_x, point.m_y, type));
                    break;
                default:
                    hbAssertFailed(489, s_0982e930);
                    break;
                }
            }
            scaled->m_paths.append(path);
        }
    }
}

void CGMapLaneRecommendation::drawElement(CGLaneRenderer *renderer, const CGLanePointerList<CGLaneFigure> &figures,
                                          const CGLaneElement &element, const CGLaneSpacing &spacing, int x) const
{
    unsigned index = element.m_shape;
    if (index < (unsigned)figures.count()) {
        const CGLaneFigure *figure = figures[index];
        if (figure) {
            CGLaneShape shape;
            buildShape(&shape, *figure, spacing, element, x);
            renderer->drawShape(shape, index, element.m_color, 0, 0);
        }
    }
}

void CGMapLaneRecommendation::drawShapes(CGLaneRenderer *renderer) const
{
    CHBTrace trace(&traceDrawShapes);
    const CGLanePointerList<CGLaneFigure> *figures;
    if (m_shapeStyle && (figures = renderer->figures(m_shapeStyle->m_figures))) {
        renderer->clear(m_shapeStyle, m_shapeStyle->m_background);
        const CGImage *image = renderer->image(m_shapeStyle->m_backImage);
        if (image)
            drawAt(renderer, image, m_shapeStyle->m_backX, m_shapeStyle->m_backY);
        unsigned laneCount = m_lanes.count() / 2;
        const CGLaneSpacing *spacing = 0;
        unsigned i = 0;
        while (m_spacings && i < m_spacingCount) {
            if (m_spacings[i].m_minLanes <= laneCount && m_spacings[i].m_maxLanes >= laneCount) {
                spacing = &m_spacings[i];
                break;
            }
            i++;
        }
        int hasStyles = m_elements && spacing;
        if (hasStyles) {
            unsigned widths[41];
            int lane;
            for (i = 0; i < 41; i++)
                widths[i] = 0;
            if (laneCount > 20)
                hbAssertFailed(574, s_0982e930);
            unsigned totalWidth = 0;
            for (i = 0; i < m_elementCount; i++) {
                if (m_elements[i].m_minLanes <= laneCount && m_elements[i].m_maxLanes >= laneCount) {
                    for (int lane = 0; lane < m_lanes.count(); lane++) {
                        if ((m_elements[i].m_highlights & 1 << m_lanes[lane].m_highlight)
                            && (m_elements[i].m_shapes & 1 << m_lanes[lane].m_shape)
                            && (m_elements[i].m_directions & directionMask(m_lanes[lane].m_type))
                            && (m_lanes[lane].m_type == 128 || m_lanes[lane].m_type == 129)) {
                            widths[lane] = m_elements[i].m_width >> 16;
                            totalWidth += widths[lane];
                        }
                    }
                }
            }
            for (lane = 0; lane < m_lanes.count(); lane++) {
                if (!widths[lane]) {
                    widths[lane] = spacing->m_width;
                    totalWidth += widths[lane];
                }
            }
            for (i = 0; i < m_elementCount; i++) {
                if (m_elements[i].m_minLanes <= laneCount && m_elements[i].m_maxLanes >= laneCount) {
                    int x = (spacing->m_centre << 16) - (totalWidth << 15);
                    for (lane = 0; lane < m_lanes.count(); lane++) {
                        x += widths[lane] << 15;
                        if ((m_elements[i].m_highlights & 1 << m_lanes[lane].m_highlight)
                            && (m_elements[i].m_shapes & 1 << m_lanes[lane].m_shape)
                            && (m_elements[i].m_directions & directionMask(m_lanes[lane].m_type)))
                            drawElement(renderer, *figures, m_elements[i], *spacing, x);
                        x += widths[lane] << 15;
                    }
                }
            }
        }
        image = renderer->image(m_shapeStyle->m_frontImage);
        if (image)
            drawAt(renderer, image, m_shapeStyle->m_frontX, m_shapeStyle->m_frontY);
    }
}
