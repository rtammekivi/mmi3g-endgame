/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sprintf=0x0804bf58 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN14CGMapStylePath7setHashEij=0x08d1c288 _ZNK20CGMapStyleProperties4flagERK14CGMapStylePathPi=0x08d1db64 _ZN15CGMapLayerColorC1Ej=0x08cf939e _ZN7CHBListI11CShortPointE6resizeEiRKS0_=0x0926ad94 _ZN7CHBListI11CShortPointE6insertEiiPKS0_=0x0926ae0c _ZN19CGMapTmcMarkerEntryC1Ev=0x09278d9c _ZN19CGMapTmcMarkerEntryD1Ev=0x09278922 _ZN7CHBListI19CGMapTmcMarkerEntryE6resizeEiRKS0_=0x092796f0 .rodata=0x099fcca0 */
#include "CHBTrace.h"
#include "CGMapStyleStreet.h"
#include "CGMapStyleTMCMarker.h"

extern const CHBTraceInfo tmcMarkerTraceInfo __asm__("d_09d857a8");
extern const char tmcName[] __asm__("s_099fcbf8");
extern const char attributesName[] __asm__("s_099fcbfc");
extern const char alignMarkerName[] __asm__("s_099fcc04");
extern const char nameText[] __asm__("s_099fcc18");
extern const char scaleText[] __asm__("s_099fcc28");
extern const char markerText[] __asm__("s_099fcc34");
extern const char pointsFormat[] __asm__("s_099fccb4");
extern const char pointCountText[] __asm__("s_099fccc0");
extern const char pointText[] __asm__("s_099fcccc");

extern "C" int sprintf(char *target, const char *format, ...);

template <> void CHBList<CShortPoint>::resize(int count, const CShortPoint &fill);
template <> void CHBList<CShortPoint>::insert(int index, int count, const CShortPoint *values);
template <> void CHBList<CGMapTmcMarkerEntry>::resize(int count, const CGMapTmcMarkerEntry &fill);

static inline void append(CHBList<CShortPoint> &points, const CShortPoint &point)
{
    points.insert(points.count(), 1, &point);
}

static inline int isSet(const int &value)
{
    return value;
}

void CGMapStyleTMCMarker::update(int isStyleChanged, int isColorChanged, int isForced)
{
    CHBTrace trace(&tmcMarkerTraceInfo);
    if (isSet(isStyleChanged) || isSet(isColorChanged) || isSet(isForced)) {
        m_entries = 0;
        m_context->m_path.set(tmcName, 3);
        m_context->m_path.setHash(m_name, 5);
        m_context->m_path.set(attributesName, 6);
        m_entryCount = m_context->m_properties.tmcMarkers(m_context->m_path, &m_entries);
        m_context->m_path.set(alignMarkerName, 6);
        m_context->m_properties.flag(m_context->m_path, &m_isAlignedOnRoad);
    }
    trace.info(nameText, m_name);
    if (m_entries) {
        unsigned i = 0;
        const SGMapStyleTmcMarker *previous = isForced ? 0 : m_marker;
        m_marker = 0;
        for (; i < m_entryCount; i++) {
            if (m_context->m_scale >= m_entries[i].m_from && m_context->m_scale <= m_entries[i].m_to) {
                m_marker = &m_entries[i].m_marker;
                break;
            }
        }
        trace.info(scaleText, m_context->m_scale);
        if (previous != m_marker) {
            m_textures.removeAll();
            if (m_marker) {
                trace.info(markerText, m_marker->m_width, m_marker->m_lineColor, m_marker->m_primitiveType, m_marker->m_color,
                           m_marker->m_outlineColor, m_marker->m_raster, m_marker->m_primitiveWidth, m_marker->m_primitiveHeight);
                m_appearance.m_primitives[0].m_points.resize(0, CShortPoint());
                m_appearance.m_line.m_width = m_marker->m_width;
                m_appearance.m_line.m_colors[0] = CGMapLayerColor(m_marker->m_lineColor);
                m_appearance.m_line.m_colors[1] = CGMapLayerColor(m_marker->m_lineColor);
                m_appearance.m_primitives[0].m_type = m_marker->m_primitiveType;
                m_appearance.m_primitives[0].m_color = CGMapLayerColor(m_marker->m_color);
                m_appearance.m_primitives[0].m_outlineColor = CGMapLayerColor(m_marker->m_outlineColor);
                m_appearance.m_primitives[0].m_raster = m_marker->m_raster;
                CGMapPrimitiveSize &size = m_appearance.m_primitives[0].m_size;
                size.m_width = m_marker->m_primitiveWidth;
                size.m_height = m_marker->m_primitiveHeight;
                m_context->adjustColor(m_appearance.m_line.m_colors[0].m_value, 1);
                m_context->adjustColor(m_appearance.m_line.m_colors[1].m_value, 1);
                m_context->adjustColor(m_appearance.m_primitives[0].m_outlineColor.m_value, 1);

                char name[20] = "";
                m_context->m_path.set(tmcName, 3);
                m_context->m_path.setHash(m_name, 5);
                sprintf(name, pointsFormat, m_marker->m_points);
                m_context->m_path.set(name, 6);
                const SGMapStreetPrimitivePoint *points = 0;
                unsigned count = m_context->m_properties.streetPrimitivePoints(m_context->m_path, &points);
                trace.info(pointCountText, count);
                if (count && points) {
                    for (i = 0; i < count; i++) {
                        trace.info(pointText, points[i].m_x, points[i].m_y);
                        append(m_appearance.m_primitives[0].m_points, CShortPoint(points[i].m_x, points[i].m_y));
                    }
                }
            }
        }
    } else {
        m_textures.removeAll();
        m_marker = 0;
    }
}
