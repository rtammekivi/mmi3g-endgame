/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CMapTypeZoomListC1Ev=0x08121258 _ZN12CMapTypeZoomC1ERKiS1_=0x08121294 _ZN12CMapTypeZoomD1Ev=0x081135f0 _ZN10CScaleListC1Ev=0x081231d0 _ZN10CScaleListD1Ev=0x08111b1c _ZN14CMapTypeScalesC1Ev=0x08d67638 _ZN18CMapTypeScalesListC1Ev=0x08120850 */
#include "MapPresCtrlConv.h"

CScaleList createDefaultScales() __asm__("FUN_08da5ea8");
CMapTypeZoomList createDefaultDayZooms() __asm__("FUN_08da621c");
CMapTypeZoomList createDefaultNightZooms() __asm__("FUN_08da634c");
CMapTypeScalesList createDefaultAutoZoomScales() __asm__("FUN_08da647c");

CScaleList createDefaultScales()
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
    scales.append(72875.0f);
    scales.append(91093.0f);
    scales.append(103239.0f);
    scales.append(121457.0f);
    scales.append(151822.0f);
    scales.append(182186.0f);
    scales.append(212550.0f);
    scales.append(242915.0f);
    scales.append(273279.0f);
    scales.append(303644.0f);
    scales.append(364373.0f);
    scales.append(425101.0f);
    scales.append(485830.0f);
    scales.append(546559.0f);
    scales.append(607288.0f);
    scales.append(910932.0f);
    scales.append(1214576.0f);
    scales.append(1518221.0f);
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

CMapTypeZoomList createDefaultDayZooms()
{
    CMapTypeZoomList zooms;
    zooms.append(CMapTypeZoom(2, 13));
    zooms.append(CMapTypeZoom(6, 13));
    zooms.append(CMapTypeZoom(4, 12));
    zooms.append(CMapTypeZoom(10, 8));
    zooms.append(CMapTypeZoom(11, 13));
    zooms.append(CMapTypeZoom(8, 8));
    zooms.append(CMapTypeZoom(1, 5));
    zooms.append(CMapTypeZoom(9, 5));
    return zooms;
}

CMapTypeZoomList createDefaultNightZooms()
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

CMapTypeScalesList createDefaultAutoZoomScales()
{
    CScaleList scales;
    CMapTypeScales entry;
    CMapTypeScalesList list;
    scales.resize(0);
    scales.append(4554.0f);
    scales.append(6072.0f);
    scales.append(12145.0f);
    entry.m_mapType = 9;
    entry.m_tilt = 400;
    entry.m_scales = scales;
    list.append(entry);
    entry.m_mapType = 1;
    entry.m_tilt = 400;
    entry.m_scales = scales;
    list.append(entry);
    entry.m_mapType = 0;
    entry.m_tilt = 1500;
    entry.m_scales = scales;
    list.append(entry);
    scales.resize(0);
    scales.append(6073.0f);
    scales.append(12145.0f);
    entry.m_mapType = 8;
    entry.m_tilt = 600;
    entry.m_scales = scales;
    list.append(entry);
    entry.m_mapType = 10;
    entry.m_tilt = 600;
    entry.m_scales = scales;
    list.append(entry);
    scales.resize(0);
    scales.append(6072.0f);
    scales.append(12145.0f);
    scales.append(24291.0f);
    entry.m_mapType = 2;
    entry.m_tilt = 1000;
    entry.m_scales = scales;
    list.append(entry);
    entry.m_mapType = 11;
    entry.m_tilt = 1000;
    entry.m_scales = scales;
    list.append(entry);
    entry.m_mapType = 4;
    entry.m_tilt = 1000;
    entry.m_scales = scales;
    list.append(entry);
    entry.m_mapType = 6;
    entry.m_tilt = 1000;
    entry.m_scales = scales;
    list.append(entry);
    return list;
}
