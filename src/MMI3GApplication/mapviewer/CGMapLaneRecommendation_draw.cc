/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK7CHBListI10CGLaneDataEixEi=0x080c1678 _ZNK23CGMapLaneRecommendation4drawEP14CGLaneRenderer=0x08d05fc0 _ZNK23CGMapLaneRecommendation10drawShapesEP14CGLaneRenderer=0x08d05b64 */
#include "CGMapLaneRecommendation.h"
#include "CGGRImage.h"
#include "CHBTrace.h"

extern const char s_0982e99c[] __asm__("s_0982e99c");
extern const char s_0982e9f0[] __asm__("s_0982e9f0");
extern const char s_0982ea14[] __asm__("s_0982ea14");
extern const char s_0982ea38[] __asm__("s_0982ea38");
extern const CHBTraceInfo traceDraw __asm__("d_09d0c888");

template <> const CGLaneData &CHBList<CGLaneData>::operator[](int i) const;

void CGMapLaneRecommendation::draw(CGLaneRenderer *renderer) const
{
    CHBTrace trace(&traceDraw);
    if (trace.isEnabled(8)) {
        for (int i = 0; i < m_lanes.count(); i++) {
            unsigned char type = m_lanes[i].m_type;
            char direction = m_lanes[i].m_direction1;
            const int &multiDirection = m_lanes[i].m_multiDirection1;
            unsigned char highlight = m_lanes[i].m_highlight;
            trace.info(s_0982e99c, i, type, direction, multiDirection, highlight);
            trace.info(s_0982e9f0, m_lanes[i].m_direction2, m_lanes[i].m_multiDirection2);
            trace.info(s_0982ea14, m_lanes[i].m_direction3, m_lanes[i].m_multiDirection3);
            trace.info(s_0982ea38, m_lanes[i].m_direction4, m_lanes[i].m_multiDirection4);
        }
    }
    if (m_version == 2) {
        drawShapes(renderer);
    } else if (m_imageStyle) {
        int i;
        int width = 0;
        int height = 0;
        int x = 0;
        for (i = 0; i < m_lanes.count(); i++) {
            const CGImage *image = laneImage(m_lanes[i], renderer);
            if (image) {
                width += image->width();
                if (image->height() > (unsigned short)height)
                    height = image->height();
            }
        }
        if (m_imageStyle->m_alignment == 1)
            x = (m_imageStyle->m_width - width) / 2;
        int left = x;
        for (i = 0; i < m_lanes.count(); i++) {
            const CGImage *image = laneImage(m_lanes[i], renderer);
            if (image) {
                if (m_version == 0)
                    renderer->drawImage(image, x, 0);
                if (m_version == 1)
                    renderer->drawImage(image, x, 0);
                x += image->width();
            }
        }
        x = left;
        for (i = 0; i < m_lanes.count(); i++) {
            const CGImage *image = laneImage(m_lanes[i], renderer);
            if (m_lanes[i].m_shape < ShapeCount && m_lanes[i].m_type != 128 && m_lanes[i].m_type != 129) {
                int id = m_shapeImages[m_lanes[i].m_highlight][m_lanes[i].m_shape];
                const CGImage *shape = renderer->image(id);
                if (shape)
                    renderer->drawImage(shape, x, 0);
            }
            if (image)
                x += image->width();
        }
    }
}
