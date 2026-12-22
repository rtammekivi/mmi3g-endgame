/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CMapViewportC1Ev=0x08d66b6c _ZN22CFeatureVisibilityListC1Ev=0x08111bec _ZN22CFeatureVisibilityListD1Ev=0x08111b94 _ZN18CFeatureVisibilityC1ERKiS1_=0x08110bcc _ZN18CFeatureVisibilityD1Ev=0x08110be2 _ZN15CFlagLayoutListC1Ev=0x0816635c _ZN11CFlagLayoutC1Eiii=0x08d66f70 _ZN16CMapTypeZoomListC1Ev=0x08121258 _ZN12CMapTypeZoomC1ERKiS1_=0x08121294 _ZN12CMapTypeZoomD1Ev=0x081135f0 _ZN10CScaleListC1Ev=0x081231d0 _ZN10CScaleListD1Ev=0x08111b1c _ZN14CMapTypeScalesC1Ev=0x08d67638 _ZN14CMapTypeScalesD1Ev=0x08111b1c _ZN18CMapTypeScalesListC1Ev=0x08120850 */
#include "MapPresCtrlConv.h"

CFeatureVisibilityList defaultFeatureVisibilities(int mapType) __asm__("FUN_08da6704");

CMapViewport defaultViewport()
{
    CMapViewport viewport;
    viewport.m_mode = 0;
    viewport.m_scale = 0.0f;
    viewport.m_x = 0;
    viewport.m_y = 0;
    viewport.m_active = 1;
    return viewport;
}

CFeatureVisibilityList featureVisibilities(int mapType)
{
    CFeatureVisibilityList result;
    result = defaultFeatureVisibilities(mapType);
    result.append(CFeatureVisibility(84, 1));
    result.append(CFeatureVisibility(87, 1));
    result.append(CFeatureVisibility(72, 1));
    return result;
}

CFlagLayoutList flagLayouts()
{
    CFlagLayoutList layouts;
    layouts.append(CFlagLayout(0, 4, 5));
    layouts.append(CFlagLayout(1, 8, 5));
    layouts.append(CFlagLayout(2, 1, 5));
    layouts.append(CFlagLayout(3, 7, 5));
    layouts.append(CFlagLayout(4, 7, 5));
    layouts.append(CFlagLayout(5, 7, 5));
    layouts.append(CFlagLayout(7, 9, 5));
    return layouts;
}

CMapTypeZoomList maximumZooms()
{
    CMapTypeZoomList zooms;
    zooms.append(CMapTypeZoom(2, 11));
    zooms.append(CMapTypeZoom(6, 11));
    zooms.append(CMapTypeZoom(4, 10));
    zooms.append(CMapTypeZoom(10, 8));
    zooms.append(CMapTypeZoom(11, 11));
    zooms.append(CMapTypeZoom(8, 8));
    zooms.append(CMapTypeZoom(1, 5));
    zooms.append(CMapTypeZoom(9, 5));
    return zooms;
}

CMapTypeZoomList minimumZooms()
{
    CMapTypeZoomList zooms;
    zooms.append(CMapTypeZoom(2, 8));
    zooms.append(CMapTypeZoom(6, 8));
    zooms.append(CMapTypeZoom(4, 6));
    zooms.append(CMapTypeZoom(10, 5));
    zooms.append(CMapTypeZoom(11, 8));
    zooms.append(CMapTypeZoom(8, 5));
    zooms.append(CMapTypeZoom(1, 3));
    zooms.append(CMapTypeZoom(9, 3));
    return zooms;
}

CScaleList mapScales()
{
    CScaleList scales;
    scales.append(1822.0f);
    scales.append(3036.0f);
    scales.append(4554.0f);
    scales.append(6072.0f);
    scales.append(12145.0f);
    scales.append(18218.0f);
    scales.append(24291.0f);
    scales.append(30364.0f);
    scales.append(45546.0f);
    scales.append(60728.0f);
    scales.append(91093.0f);
    scales.append(121457.0f);
    scales.append(151822.0f);
    scales.append(182186.0f);
    scales.append(242915.0f);
    scales.append(303644.0f);
    scales.append(364373.0f);
    scales.append(435000.0f);
    scales.append(607288.0f);
    scales.append(910932.0f);
    scales.append(1214576.0f);
    scales.append(1821865.0f);
    scales.append(2429153.0f);
    scales.append(3036442.0f);
    scales.append(3643730.0f);
    scales.append(4251019.0f);
    scales.append(4858307.0f);
    scales.append(5465596.0f);
    scales.append(6072884.0f);
    scales.append(7591105.0f);
    scales.append(9109326.0f);
    scales.append(10627548.0f);
    scales.append(12145769.0f);
    scales.append(15182211.0f);
    scales.append(18218652.0f);
    scales.append(24291538.0f);
    scales.append(30364424.0f);
    scales.append(36437308.0f);
    return scales;
}

CMapTypeScalesList tiltScales()
{
    CScaleList scales;
    CMapTypeScales mapType;
    CMapTypeScalesList result;
    scales.resize(0);
    scales.append(4554.0f);
    scales.append(6072.0f);
    scales.append(12145.0f);
    mapType.m_mapType = 9;
    mapType.m_tilt = 400;
    mapType.m_scales = scales;
    result.append(mapType);
    mapType.m_mapType = 1;
    mapType.m_tilt = 400;
    mapType.m_scales = scales;
    result.append(mapType);
    mapType.m_mapType = 0;
    mapType.m_tilt = 1500;
    mapType.m_scales = scales;
    result.append(mapType);
    scales.resize(0);
    scales.append(6073.0f);
    scales.append(12145.0f);
    mapType.m_mapType = 8;
    mapType.m_tilt = 600;
    mapType.m_scales = scales;
    result.append(mapType);
    mapType.m_mapType = 10;
    mapType.m_tilt = 600;
    mapType.m_scales = scales;
    result.append(mapType);
    scales.resize(0);
    scales.append(6072.0f);
    scales.append(12145.0f);
    scales.append(24291.0f);
    mapType.m_mapType = 2;
    mapType.m_tilt = 1000;
    mapType.m_scales = scales;
    result.append(mapType);
    mapType.m_mapType = 11;
    mapType.m_tilt = 1000;
    mapType.m_scales = scales;
    result.append(mapType);
    mapType.m_mapType = 4;
    mapType.m_tilt = 1000;
    mapType.m_scales = scales;
    result.append(mapType);
    mapType.m_mapType = 6;
    mapType.m_tilt = 1000;
    mapType.m_scales = scales;
    result.append(mapType);
    return result;
}
