/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN18CMostArrayPositionC1Ev=0x081b030c _ZN18CMostArrayPositionD1Ev=0x081b0388 _ZN15CMostColumnListC1Ei=0x081b5dbc _ZN15CMostColumnListD1Ev=0x0808588c _ZN7CHBListIhE6insertEiiPKh=0x080669f4 */
#include "CGGdbMostRouteProvider.h"

enum { ColumnParent = 10, ColumnType = 12, ColumnLength = 13, ColumnRoadClass = 25, ColumnPositionX = 27, ColumnPositionY = 28, ColumnAttributes = 45, ColumnStatus = 129, ColumnVector = 130, ColumnVectorType = 135, ColumnVectorFlags = 137, ColumnHeading = 138, ColumnCurve = 139, ColumnDistance = 140, ColumnSpeed = 141, ColumnRouteAttributes = 142, ColumnAdditional = 143 };

extern const CGnTraceContext traceVectors __asm__("d_09811a64");
extern const CGnTraceContext traceWays __asm__("d_09811a70");
extern const CGnTraceContext traceWay __asm__("d_09811a7c");
extern const CGnTraceContext traceTrips __asm__("d_09811a88");
extern const CGnTraceContext traceTrip __asm__("d_09811a94");
extern const CGnTraceContext traceRoot __asm__("d_09811aa0");
extern const char textVectors[] __asm__("s_09810b54");
extern const char textWays[] __asm__("s_09810bf8");
extern const char textWay[] __asm__("s_09810c88");
extern const char textTrips[] __asm__("s_09810cf8");
extern const char textTrip[] __asm__("s_09810db4");
extern const char textRoot[] __asm__("s_09810e18");

void CGGdbMostRouteProvider::requestVectors(const SGRouteKey &key, unsigned index)
{
    CGnTraceScope trace(&traceVectors);
    CMostArrayPosition position;
    CMostColumnList columns(16);
    unsigned object[4];
    object[0] = key.m_words[0];
    object[1] = key.m_words[1];
    object[2] = key.m_words[2];
    object[3] = key.m_words[3];
    position.setObject(object[0], object[1], object[2], object[3]);
    {
        char text[48];
        GN_TRACE(&traceVectors, GnInfo, (textVectors, m_navId, key.format(text), index));
    }
    columns.add(ColumnPositionX);
    columns.add(ColumnPositionY);
    columns.add(ColumnAttributes);
    columns.add(ColumnVector);
    columns.add(ColumnVectorType);
    columns.add(ColumnVectorFlags);
    columns.add(ColumnHeading);
    columns.add(ColumnCurve);
    columns.add(ColumnSpeed);
    columns.add(ColumnRouteAttributes);
    columns.add(ColumnAdditional);
    unsigned char option = m_mrd.m_option << 4;
    m_mrd.m_handle = m_routeDataRequest.request(position, -1, index, 4, columns, option);
    m_mrd.m_timeouts = 0;
    m_mrd.m_index = index;
}

void CGGdbMostRouteProvider::requestWays(const SGRouteKey &key, unsigned index)
{
    CGnTraceScope trace(&traceWays);
    CMostArrayPosition position;
    CMostColumnList columns(8);
    unsigned object[4];
    object[0] = key.m_words[0];
    object[1] = key.m_words[1];
    object[2] = key.m_words[2];
    object[3] = key.m_words[3];
    position.setObject(object[0], object[1], object[2], object[3]);
    {
        char text[48];
        GN_TRACE(&traceWays, GnInfo, (textWays, m_navId, key.format(text), index));
    }
    columns.add(ColumnParent);
    columns.add(ColumnType);
    columns.add(ColumnLength);
    columns.add(ColumnDistance);
    columns.add(ColumnRoadClass);
    columns.add(ColumnPositionY);
    columns.add(ColumnAttributes);
    columns.add(ColumnStatus);
    columns.add(ColumnRouteAttributes);
    unsigned char option = m_mrd.m_option << 4;
    m_mrd.m_handle = m_routeDataRequest.request(position, -1, index, 1, columns, option);
    m_mrd.m_timeouts = 0;
    m_mrd.m_index = index;
}

void CGGdbMostRouteProvider::requestWay(const SGRouteKey &key)
{
    CGnTraceScope trace(&traceWay);
    CMostArrayPosition position;
    CMostColumnList columns(8);
    unsigned object[4];
    object[0] = key.m_words[0];
    object[1] = key.m_words[1];
    object[2] = key.m_words[2];
    object[3] = key.m_words[3];
    position.setObject(object[0], object[1], object[2], object[3]);
    {
        char text[48];
        GN_TRACE(&traceWay, GnInfo, (textWay, m_navId, key.format(text)));
    }
    columns.add(ColumnParent);
    columns.add(ColumnType);
    columns.add(ColumnLength);
    columns.add(ColumnDistance);
    columns.add(ColumnRoadClass);
    columns.add(ColumnPositionY);
    columns.add(ColumnAttributes);
    columns.add(ColumnStatus);
    columns.add(ColumnRouteAttributes);
    unsigned char option = m_mrd.m_option << 4;
    m_mrd.m_handle = m_routeDataRequest.request(position, -1, 0, 0, columns, option);
    m_mrd.m_timeouts = 0;
    m_mrd.m_index = 0;
}

void CGGdbMostRouteProvider::requestTrips(unsigned index)
{
    CGnTraceScope trace(&traceTrips);
    CMostArrayPosition position;
    CMostColumnList columns(8);
    GN_TRACE(&traceTrips, GnInfo, (textTrips, m_navId, m_navId, index));
    columns.add(ColumnParent);
    columns.add(ColumnType);
    columns.add(ColumnStatus);
    unsigned char option = m_mrd.m_option << 4;
    m_mrd.m_handle = m_routeDataRequest.request(position, -1, index, 1, columns, option);
    m_mrd.m_timeouts = 0;
    m_mrd.m_index = index;
}

void CGGdbMostRouteProvider::requestTrip(const SGRouteKey &key)
{
    CGnTraceScope trace(&traceTrip);
    CMostArrayPosition position;
    CMostColumnList columns(8);
    unsigned object[4];
    object[0] = key.m_words[0];
    object[1] = key.m_words[1];
    object[2] = key.m_words[2];
    object[3] = key.m_words[3];
    position.setObject(object[0], object[1], object[2], object[3]);
    {
        char text[48];
        GN_TRACE(&traceTrip, GnInfo, (textTrip, m_navId, key.format(text)));
    }
    columns.add(ColumnParent);
    columns.add(ColumnType);
    columns.add(ColumnStatus);
    unsigned char option = m_mrd.m_option << 4;
    m_mrd.m_handle = m_routeDataRequest.request(position, -1, 0, 0, columns, option);
    m_mrd.m_timeouts = 0;
    m_mrd.m_index = 0;
}

void CGGdbMostRouteProvider::requestRoot()
{
    CGnTraceScope trace(&traceRoot);
    GN_TRACE(&traceRoot, GnInfo, (textRoot, m_navId, m_navId));
    CMostArrayPosition position;
    CMostColumnList columns(8);
    columns.add(ColumnParent);
    columns.add(ColumnType);
    columns.add(ColumnStatus);
    unsigned char option = m_mrd.m_option << 4;
    m_mrd.m_handle = m_routeDataRequest.request(position, -1, 0, 0, columns, option);
    m_mrd.m_timeouts = 0;
    m_mrd.m_index = 0;
}
