/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZdlPv=0x0807e414 _ZTV19CGMapStyleTMCMarker=0x099fcbc0 _ZN19CGMapStyleTMCMarkerC1EP17CGMapPointContextj=0x09278ff8 _ZN19CGMapStyleTMCMarkerD1Ev=0x09278ee4 _ZN19CGMapStyleTMCMarkerD0Ev=0x09278e04 _ZN10CGMapStyleC2EP17CGMapPointContext=0x0926b9c8 _ZN10CGMapStyleD2Ev=0x0926b9e4 _ZN10CGMapStyle6style2Ev=0x0926ba30 _ZN10CGMapStyle9isVisibleEv=0x0926ba54 _ZN10CGMapStyle9isEnabledEv=0x0926ba78 _ZN10CGMapStyle10setEnabledEi=0x0926ba88 _ZN19CGMapLineAppearanceC1Ev=0x09336a00 _ZN18CGMapPrimitiveSizeC1ERKS_=0x092788f0 _ZN18CGMapPrimitiveSizeD1Ev=0x0926a286 _ZN7CHBListI11CShortPointED1Ev=0x0926a294 _ZN7CHBListI11CShortPointEC1ERKS1_=0x092789bc _ZN7CHBListI11CShortPointEixEi=0x09278930 _ZN7CHBListI11CShortPointE7reserveEi=0x0926acec _ZN7CHBListI11CShortPointE6insertEiiPKS0_=0x0926ae0c _ZN22CGMapTmcMarkerTexturesC1Ev=0x09278fe0 _ZN22CGMapTmcMarkerTexturesD1Ev=0x09278dec _ZN19CGMapTmcMarkerEntryC1ERK17SGMapTmcMarkerKeyRKi=0x09278908 _ZN19CGMapTmcMarkerEntryD1Ev=0x09278922 _ZNK7CHBListI19CGMapTmcMarkerEntryEixEi=0x09278c6c _ZNK13CHBSortedListI19CGMapTmcMarkerEntry21CGMapTmcMarkerCompareE4findERKS0_=0x09279194 _ZN13CHBSortedListI19CGMapTmcMarkerEntry21CGMapTmcMarkerCompareE12insertSortedERKS0_=0x09279430 */
#include "CGMapStyleTMCMarker.h"

CGMapStyleTMCMarker::CGMapStyleTMCMarker(CGMapPointContext *context, unsigned name)
    : CGMapStyle(context), m_entryCount(0), m_entries(0), m_marker(0), m_name(name), m_isAlignedOnRoad(0)
{
    m_rightEnd = ((CGMapLineTextures *)m_context->m_device)->create(endAppearance(0));
    m_leftEnd = ((CGMapLineTextures *)m_context->m_device)->create(endAppearance(1));
}

CGMapStyleTMCMarker::~CGMapStyleTMCMarker()
{
    m_entries = 0;
    m_marker = 0;
    for (int i = 0; i < m_textures.count(); i++)
        ((CGMapLineTextures *)m_context->m_device)->release(m_textures.at(i).m_value);
    if (m_rightEnd)
        ((CGMapLineTextures *)m_context->m_device)->release(m_rightEnd);
    if (m_rightEnd)
        ((CGMapLineTextures *)m_context->m_device)->release(m_leftEnd);
}

CGMapLineAppearance CGMapStyleTMCMarker::endAppearance(int isLeft)
{
    CGMapLineAppearance result;
    if (m_marker) {
        CHBList<CShortPoint> &points = result.m_primitives[0].m_points;
        points.reserve(2);
        CShortPoint point;
        points.insert(points.count(), 1, &point);
        int width = m_marker->m_width;
        point.m_x = isLeft ? -width : width;
        point.m_y = -width;
        points.insert(points.count(), 1, &point);
        result.m_primitives[0].m_color.m_channels.m_blue = m_marker->m_color;
        result.m_primitives[0].m_color.m_channels.m_green = m_marker->m_color >> 8;
        result.m_primitives[0].m_color.m_channels.m_red = m_marker->m_color >> 16;
        result.m_primitives[0].m_color.m_channels.m_alpha = m_marker->m_color >> 24;
        result.m_primitives[0].m_type = 1;
        result.m_primitives[0].m_raster = m_marker->m_raster;
    }
    return result;
}

int CGMapStyleTMCMarker::texture(int isLeft, int length)
{
    int result = 0;
    if (m_marker) {
        SGMapTmcMarkerKey key(length, isLeft);
        int index = m_textures.indexOf(key);
        if (index < 0) {
            m_textures.insertSorted(CGMapTmcMarkerEntry(key, ((CGMapLineTextures *)m_context->m_device)->create(appearance(isLeft, length))));
            index = m_textures.indexOf(key);
        }
        result = m_textures.at(index).m_value;
    }
    return result;
}
