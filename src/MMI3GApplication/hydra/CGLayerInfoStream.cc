/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CHBMessageLists.h"

CHBMessageStream &operator<<(CHBMessageStream &stream, const CGLayerInfo &info) __asm__("FUN_08c8bd08");
CHBMessageStream &operator>>(CHBMessageStream &stream, CGLayerInfo &info) __asm__("FUN_08c8c094");
CHBMessageStream &write(const CHBStringList &list, CHBMessageStream &stream) __asm__("FUN_0806c720");
CHBMessageStream &read(CHBStringList &list, CHBMessageStream &stream) __asm__("FUN_0806c67c");

CHBMessageStream &operator<<(CHBMessageStream &stream, const CGLayerInfo &info)
{
    unsigned char type = info.m_type;
    put(stream, type);
    put(stream, info.m_handle);
    switch (info.m_type) {
    case CGLayerInfo::Tile: {
        unsigned char kind = info.m_tile.m_0;
        put(stream, kind);
        put(stream, info.m_tile.m_bounding.m_left);
        put(stream, info.m_tile.m_bounding.m_top);
        put(stream, info.m_tile.m_bounding.m_right);
        put(stream, info.m_tile.m_bounding.m_bottom);
        put(stream, info.m_tile.m_minimumScale);
        put(stream, info.m_tile.m_maximumScale);
        put(stream, info.m_tile.m_1c);
        write(info.m_tile.m_20, stream);
        write(info.m_tile.m_30, stream);
        write(info.m_tile.m_40, stream);
        write(info.m_tile.m_50, stream);
        break;
    }
    case CGLayerInfo::RouteTile: {
        unsigned char kind = info.m_routeTile.m_0;
        put(stream, kind);
        put(stream, info.m_routeTile.m_bounding.m_left);
        put(stream, info.m_routeTile.m_bounding.m_top);
        put(stream, info.m_routeTile.m_bounding.m_right);
        put(stream, info.m_routeTile.m_bounding.m_bottom);
        put(stream, info.m_routeTile.m_minimumScale);
        put(stream, info.m_routeTile.m_maximumScale);
        put(stream, info.m_routeTile.m_1c);
        write(info.m_routeTile.m_20, stream);
        write(info.m_routeTile.m_30, stream);
        write(info.m_routeTile.m_40, stream);
        write(info.m_routeTile.m_50, stream);
        unsigned char routeType = info.m_routeTile.m_routeType;
        put(stream, routeType);
        put(stream, info.m_routeTile.m_routeKey.m_0);
        put(stream, info.m_routeTile.m_routeKey.m_4);
        put(stream, info.m_routeTile.m_routeKey.m_8);
        put(stream, info.m_routeTile.m_routeKey.m_c);
        put(stream, info.m_routeTile.m_stamp);
        break;
    }
    case CGLayerInfo::Scenery:
        put(stream, info.m_scenery.m_bounding.m_left);
        put(stream, info.m_scenery.m_bounding.m_top);
        put(stream, info.m_scenery.m_bounding.m_right);
        put(stream, info.m_scenery.m_bounding.m_bottom);
        put(stream, info.m_scenery.m_lods);
        break;
    case CGLayerInfo::Image:
        break;
    case CGLayerInfo::Surface:
        put(stream, info.m_surface.m_bounding.m_left);
        put(stream, info.m_surface.m_bounding.m_top);
        put(stream, info.m_surface.m_bounding.m_right);
        put(stream, info.m_surface.m_bounding.m_bottom);
        put(stream, info.m_surface.m_level);
        break;
    case CGLayerInfo::SoarTerrain:
        put(stream, info.m_soarTerrain.m_bounding.m_left);
        put(stream, info.m_soarTerrain.m_bounding.m_top);
        put(stream, info.m_soarTerrain.m_bounding.m_right);
        put(stream, info.m_soarTerrain.m_bounding.m_bottom);
        put(stream, info.m_soarTerrain.m_10);
        put(stream, info.m_soarTerrain.m_18);
        put(stream, info.m_soarTerrain.m_depth);
        put(stream, info.m_soarTerrain.m_24[0]);
        put(stream, info.m_soarTerrain.m_24[1]);
        put(stream, info.m_soarTerrain.m_24[2]);
        break;
    }
    return stream;
}

CHBMessageStream &operator>>(CHBMessageStream &stream, CGLayerInfo &info)
{
    unsigned char type = 0;
    get(stream, type);
    info.m_type = type;
    get(stream, info.m_handle);
    switch (info.m_type) {
    case CGLayerInfo::Tile: {
        unsigned char kind = 0;
        get(stream, kind);
        info.m_tile.m_0 = kind;
        get(stream, info.m_tile.m_bounding.m_left);
        get(stream, info.m_tile.m_bounding.m_top);
        get(stream, info.m_tile.m_bounding.m_right);
        get(stream, info.m_tile.m_bounding.m_bottom);
        get(stream, info.m_tile.m_minimumScale);
        get(stream, info.m_tile.m_maximumScale);
        get(stream, info.m_tile.m_1c);
        read(info.m_tile.m_20, stream);
        read(info.m_tile.m_30, stream);
        read(info.m_tile.m_40, stream);
        read(info.m_tile.m_50, stream);
        break;
    }
    case CGLayerInfo::RouteTile: {
        unsigned char kind = 0;
        unsigned char routeType = 0;
        get(stream, kind);
        info.m_routeTile.m_0 = kind;
        get(stream, info.m_routeTile.m_bounding.m_left);
        get(stream, info.m_routeTile.m_bounding.m_top);
        get(stream, info.m_routeTile.m_bounding.m_right);
        get(stream, info.m_routeTile.m_bounding.m_bottom);
        get(stream, info.m_routeTile.m_minimumScale);
        get(stream, info.m_routeTile.m_maximumScale);
        get(stream, info.m_routeTile.m_1c);
        read(info.m_routeTile.m_20, stream);
        read(info.m_routeTile.m_30, stream);
        read(info.m_routeTile.m_40, stream);
        read(info.m_routeTile.m_50, stream);
        get(stream, routeType);
        info.m_routeTile.m_routeType = routeType;
        get(stream, info.m_routeTile.m_routeKey.m_0);
        get(stream, info.m_routeTile.m_routeKey.m_4);
        get(stream, info.m_routeTile.m_routeKey.m_8);
        get(stream, info.m_routeTile.m_routeKey.m_c);
        get(stream, info.m_routeTile.m_stamp);
        break;
    }
    case CGLayerInfo::Scenery:
        get(stream, info.m_scenery.m_bounding.m_left);
        get(stream, info.m_scenery.m_bounding.m_top);
        get(stream, info.m_scenery.m_bounding.m_right);
        get(stream, info.m_scenery.m_bounding.m_bottom);
        get(stream, info.m_scenery.m_lods);
        break;
    case CGLayerInfo::Image:
        break;
    case CGLayerInfo::Surface:
        get(stream, info.m_surface.m_bounding.m_left);
        get(stream, info.m_surface.m_bounding.m_top);
        get(stream, info.m_surface.m_bounding.m_right);
        get(stream, info.m_surface.m_bounding.m_bottom);
        get(stream, info.m_surface.m_level);
        break;
    case CGLayerInfo::SoarTerrain:
        get(stream, info.m_soarTerrain.m_bounding.m_left);
        get(stream, info.m_soarTerrain.m_bounding.m_top);
        get(stream, info.m_soarTerrain.m_bounding.m_right);
        get(stream, info.m_soarTerrain.m_bounding.m_bottom);
        get(stream, info.m_soarTerrain.m_10);
        get(stream, info.m_soarTerrain.m_18);
        get(stream, info.m_soarTerrain.m_depth);
        get(stream, info.m_soarTerrain.m_24[0]);
        get(stream, info.m_soarTerrain.m_24[1]);
        get(stream, info.m_soarTerrain.m_24[2]);
        break;
    }
    return stream;
}
