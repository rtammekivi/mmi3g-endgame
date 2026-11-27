/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class RouteOptions {
    public long routeOptions;
    public long routeOptions2;
    public static final int ROUTE_CALC_INVALID = 0;
    public static final int ROUTE_CALC_TYPE_FAST = 1;
    public static final int ROUTE_CALC_TYPE_SHORT = 2;
    public static final int ROUTE_CALC_TYPE_SCENIC = 3;
    public static final int ROUTE_CALC_TYPE_WAYPOINT = 4;
    public static final int ROUTE_CALC_TYPE_OPTIMAL = 5;
    public static final long ROUTE_OPT_FASTESTROUTE = 1L;
    public static final long ROUTE_OPT_SHORTESTROUTE = 2L;
    public static final long ROUTE_OPT_SCENICROUTE = 4L;
    public static final long ROUTE_OPT_WAYPOINTNAVIGATION = 8L;
    public static final long ROUTE_OPT_DYNAMICROUTE = 16L;
    public static final long ROUTE_OPT_AVOIDMOTORWAYS = 32L;
    public static final long ROUTE_OPT_AVOIDFERRIES = 64L;
    public static final long ROUTE_OPT_AVOIDTOLLROADS = 128L;
    public static final long ROUTE_OPT_AVOIDTUNNELS = 256L;
    public static final long ROUTE_OPT_AVOIDLEFT_RIGHTTURN = 512L;
    public static final long ROUTE_OPT_AVOIDSLOPES = 1024L;
    public static final long ROUTE_OPT_AVOIDVIGNETTE = 2048L;
    public static final long ROUTE_OPT_AVOIDCARTRAIN = 4096L;
    public static final long ROUTE_OPT_AVOIDTIMEDOMAIN = 8192L;
    public static final long ROUTE_OPT_AVOIDUNPAVED = 16384L;
    public static final long ROUTE_OPT_AVOIDBORDER = 32768L;
    public static final long ROUTE_OPT_AVOIDIPD = 65536L;
    public static final long ROUTE_OPT_EXCLUDEMOTORWAYS = 131072L;
    public static final long ROUTE_OPT_EXCLUDEFERRIES = 262144L;
    public static final long ROUTE_OPT_EXCLUDETOLLROADS = 524288L;
    public static final long ROUTE_OPT_EXCLUDETUNNELS = 0x100000L;
    public static final long ROUTE_OPT_EXCLUDELEFT_RIGHTTURN = 0x200000L;
    public static final long ROUTE_OPT_EXCLUDESLOPES = 0x400000L;
    public static final long ROUTE_OPT_EXCLUDEVIGNETTE = 0x800000L;
    public static final long ROUTE_OPT_EXCLUDECARTRAIN = 0x1000000L;
    public static final long ROUTE_OPT_EXCLUDETIMEDOMAIN = 0x2000000L;
    public static final long ROUTE_OPT_EXCLUDEUNPAVED = 0x4000000L;
    public static final long ROUTE_OPT_EXCLUDEBORDER = 0x8000000L;
    public static final long ROUTE_OPT_EXCLUDEIPD = 0x10000000L;
    public static final long ROUTE_OPT_ENABLEETA = 0x20000000L;
    public static final long ROUTE_OPT_USEEXPANDOPTIONS = 0x80000000L;
    public static final long ROUTE_OPT2_DESTINATIONCITYAREA = 1L;
    public static final long ROUTE_OPT2_PREFERMOTORWAYS = 2L;
    public static final long ROUTE_OPT2_PREFERFERRIES = 4L;
    public static final long ROUTE_OPT2_PREFERTOLLROADS = 8L;
    public static final long ROUTE_OPT2_PREFERTUNNELS = 16L;
    public static final long ROUTE_OPT2_PREFERLEFT_RIGHTTURN = 32L;
    public static final long ROUTE_OPT2_PREFERSLOPES = 64L;
    public static final long ROUTE_OPT2_PREFERVIGNETTE = 128L;
    public static final long ROUTE_OPT2_PREFERCARTRAIN = 256L;
    public static final long ROUTE_OPT2_PREFERTIMEDOMAIN = 512L;
    public static final long ROUTE_OPT2_PREFERUNPAVED = 1024L;
    public static final long ROUTE_OPT2_PREFERBORDER = 2048L;
    public static final long ROUTE_OPT2_PREFERIPD = 4096L;
    public static final long ROUTE_OPT2_TRAILNEARESTPOINT = 131072L;
    public static final long ROUTE_OPT2_TRAILREVERSE = 262144L;
    public static final long ROUTE_OPT2_OPTIMALROUTE = 524288L;
    public static final long ROUTE_OPT_SET_FOR_ROUTE_CALC_TYPE_ALL = 15L;

    public RouteOptions() {
        this.routeOptions = 0L;
        this.routeOptions2 = 0L;
    }

    public RouteOptions(long l, long l2) {
        this.routeOptions = l;
        this.routeOptions2 = l2;
    }

    public long getRouteOptions() {
        return this.routeOptions;
    }

    public long getRouteOptions2() {
        return this.routeOptions2;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RouteOptions(");
        stringWriter.write(String.valueOf(this.routeOptions));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.routeOptions2));
        stringWriter.write(")");
        return stringWriter.toString();
    }

    public final int getRouteCalcType() {
        if (this.areRouteOptionBitsSet(1L)) {
            return 1;
        }
        if (this.areRouteOptionBitsSet(2L)) {
            return 2;
        }
        if (this.areRouteOptionBitsSet(4L)) {
            return 3;
        }
        if (this.areRouteOptionBitsSet(8L)) {
            return 4;
        }
        if ((this.routeOptions & 0x80000000L) == 0x80000000L && (this.routeOptions2 & 0x80000L) == 524288L) {
            return 5;
        }
        return 0;
    }

    public final void setRouteCalcType(int n) {
        switch (n) {
            case 1: 
            case 2: 
            case 3: 
            case 4: {
                this.routeOptions2 &= 0xFFFFFFFFFFF7FFFFL;
                break;
            }
            default:
        }
        switch (n) {
            case 1: {
                this.setOptimalRoute(false);
                this.setAndClearRouteOptionBits(1L);
                break;
            }
            case 2: {
                this.setOptimalRoute(false);
                this.setAndClearRouteOptionBits(2L);
                break;
            }
            case 3: {
                this.setOptimalRoute(false);
                this.setAndClearRouteOptionBits(4L);
                break;
            }
            case 4: {
                this.setOptimalRoute(false);
                this.setAndClearRouteOptionBits(8L);
                break;
            }
            case 5: {
                this.clearRouteOptionBits(15L);
                this.routeOptions |= 0x80000000L;
                this.routeOptions2 |= 0x80000L;
                break;
            }
            case 0: 
        }
    }

    public final boolean isDynamic() {
        return this.areRouteOptionBitsSet(16L);
    }

    public final boolean isWaypoint() {
        return this.areRouteOptionBitsSet(8L);
    }

    public final boolean isAvoidMotorways() {
        return this.areRouteOptionBitsSet(32L);
    }

    public final boolean isAvoidFerries() {
        return this.areRouteOptionBitsSet(64L);
    }

    public final boolean isAvoidTollroads() {
        return this.areRouteOptionBitsSet(128L);
    }

    public final boolean isAvoidTunnels() {
        return this.areRouteOptionBitsSet(256L);
    }

    public final boolean isAvoidCarTrain() {
        return this.areRouteOptionBitsSet(4096L);
    }

    public final boolean isAvoidVignette() {
        return this.areRouteOptionBitsSet(2048L);
    }

    public final boolean isAvoidLeft_RightTurn() {
        return this.areRouteOptionBitsSet(512L);
    }

    public final boolean isAvoidSlopes() {
        return this.areRouteOptionBitsSet(1024L);
    }

    public final boolean isExcludeMotorways() {
        return this.areRouteOptionBitsSet(131072L);
    }

    public final boolean isExcludeFerries() {
        return this.areRouteOptionBitsSet(262144L);
    }

    public final boolean isExcludeTollroads() {
        return this.areRouteOptionBitsSet(524288L);
    }

    public final boolean isExcludeTunnels() {
        return this.areRouteOptionBitsSet(0x100000L);
    }

    public final boolean isExcludeCarTrain() {
        return this.areRouteOptionBitsSet(0x1000000L);
    }

    public final boolean isExcludeVignette() {
        return this.areRouteOptionBitsSet(0x800000L);
    }

    public final boolean isExcludeLeft_RightTurn() {
        return this.areRouteOptionBitsSet(0x200000L);
    }

    public final boolean isDestinationCityArea() {
        return this.areRouteOption2BitsSet(1L);
    }

    public final boolean isPreferMotorways() {
        return this.areRouteOption2BitsSet(2L);
    }

    public final boolean isPreferFerries() {
        return this.areRouteOption2BitsSet(4L);
    }

    public final boolean isPreferTollRoads() {
        return this.areRouteOption2BitsSet(8L);
    }

    public final boolean isPreferTunnels() {
        return this.areRouteOption2BitsSet(16L);
    }

    public final boolean isPreferLeft_RightTurn() {
        return this.areRouteOption2BitsSet(32L);
    }

    public final boolean isPreferSlopes() {
        return this.areRouteOption2BitsSet(64L);
    }

    public final boolean isPreferVignette() {
        return this.areRouteOption2BitsSet(128L);
    }

    public final boolean isPreferCarTrain() {
        return this.areRouteOption2BitsSet(256L);
    }

    public final boolean isPreferTimeDomain() {
        return this.areRouteOption2BitsSet(512L);
    }

    public final boolean isPreferUnpaved() {
        return this.areRouteOption2BitsSet(1024L);
    }

    public final boolean isPreferBorder() {
        return this.areRouteOption2BitsSet(2048L);
    }

    public final boolean isPreferIPD() {
        return this.areRouteOption2BitsSet(4096L);
    }

    public final boolean isTrailNearestPoint() {
        return this.areRouteOption2BitsSet(131072L);
    }

    public final boolean isTrailReverse() {
        return this.areRouteOption2BitsSet(262144L);
    }

    public final boolean isOptimalRoute() {
        return this.areRouteOption2BitsSet(524288L);
    }

    public final void setDynamic(boolean bl) {
        this.setNotClearRouteOptionBits(16L, bl);
    }

    public final void setWaypoint(boolean bl) {
        this.setNotClearRouteOptionBits(8L, bl);
    }

    public final void setAvoidMotorways(boolean bl) {
        this.setNotClearRouteOptionBits(32L, bl);
    }

    public final void setAvoidFerries(boolean bl) {
        this.setNotClearRouteOptionBits(64L, bl);
    }

    public final void setAvoidTollroads(boolean bl) {
        this.setNotClearRouteOptionBits(128L, bl);
    }

    public final void setAvoidTunnels(boolean bl) {
        this.setNotClearRouteOptionBits(256L, bl);
    }

    public final void setAvoidLeft_RightTurn(boolean bl) {
        this.setNotClearRouteOptionBits(512L, bl);
    }

    public final void setAvoidSlopes(boolean bl) {
        this.setNotClearRouteOptionBits(1024L, bl);
    }

    public final void setAvoidVignette(boolean bl) {
        this.setNotClearRouteOptionBits(2048L, bl);
    }

    public final void setAvoidCarTrain(boolean bl) {
        this.setNotClearRouteOptionBits(4096L, bl);
    }

    public final void setAvoidTimeDomain(boolean bl) {
        this.setNotClearRouteOptionBits(8192L, bl);
    }

    public final void setAvoidUnpaved(boolean bl) {
        this.setNotClearRouteOptionBits(16384L, bl);
    }

    public final void setAvoidBorder(boolean bl) {
        this.setNotClearRouteOptionBits(32768L, bl);
    }

    public final void setAvoidIPD(boolean bl) {
        this.setNotClearRouteOptionBits(65536L, bl);
    }

    public final void setAvoidSeasonalRestricted(boolean bl) {
    }

    public final void setExcludeMotorways(boolean bl) {
        this.setNotClearRouteOptionBits(131072L, bl);
    }

    public final void setExcludeFerries(boolean bl) {
        this.setNotClearRouteOptionBits(262144L, bl);
    }

    public final void setExcludeTollroads(boolean bl) {
        this.setNotClearRouteOptionBits(524288L, bl);
    }

    public final void setExcludeTunnels(boolean bl) {
        this.setNotClearRouteOptionBits(0x100000L, bl);
    }

    public final void setExcludeLeft_RightTurn(boolean bl) {
        this.setNotClearRouteOptionBits(0x200000L, bl);
    }

    public final void setExcludeSlopes(boolean bl) {
        this.setNotClearRouteOptionBits(0x400000L, bl);
    }

    public final void setExcludeVignette(boolean bl) {
        this.setNotClearRouteOptionBits(0x800000L, bl);
    }

    public final void setExcludeCarTrain(boolean bl) {
        this.setNotClearRouteOptionBits(0x1000000L, bl);
    }

    public final void setExcludeTimeDomain(boolean bl) {
        this.setNotClearRouteOptionBits(0x2000000L, bl);
    }

    public final void setExcludeUnpaved(boolean bl) {
        this.setNotClearRouteOptionBits(0x4000000L, bl);
    }

    public final void setExcludeBorder(boolean bl) {
        this.setNotClearRouteOptionBits(0x8000000L, bl);
    }

    public final void setExcludeIPD(boolean bl) {
        this.setNotClearRouteOptionBits(0x10000000L, bl);
    }

    public final void setExcludeSeasonalRestricted(boolean bl) {
    }

    public final void setDestinationCityArea(boolean bl) {
        this.setNotClearRouteOption2Bits(1L, bl);
    }

    public final void setPreferMotorways(boolean bl) {
        this.setNotClearRouteOption2Bits(2L, bl);
    }

    public final void setPreferFerries(boolean bl) {
        this.setNotClearRouteOption2Bits(4L, bl);
    }

    public final void setPreferTollRoads(boolean bl) {
        this.setNotClearRouteOption2Bits(8L, bl);
    }

    public final void setPreferTunnels(boolean bl) {
        this.setNotClearRouteOption2Bits(16L, bl);
    }

    public final void setPreferLeft_RightTurn(boolean bl) {
        this.setNotClearRouteOption2Bits(32L, bl);
    }

    public final void setPreferSlopes(boolean bl) {
        this.setNotClearRouteOption2Bits(64L, bl);
    }

    public final void setPreferVignette(boolean bl) {
        this.setNotClearRouteOption2Bits(128L, bl);
    }

    public final void setPreferCarTrain(boolean bl) {
        this.setNotClearRouteOption2Bits(256L, bl);
    }

    public final void setPreferTimeDomain(boolean bl) {
        this.setNotClearRouteOption2Bits(512L, bl);
    }

    public final void setPreferUnpaved(boolean bl) {
        this.setNotClearRouteOption2Bits(1024L, bl);
    }

    public final void setPreferBorder(boolean bl) {
        this.setNotClearRouteOption2Bits(2048L, bl);
    }

    public final void setPreferIPD(boolean bl) {
        this.setNotClearRouteOption2Bits(4096L, bl);
    }

    public final void setTrailNearestPoint(boolean bl) {
        this.setNotClearRouteOption2Bits(131072L, bl);
    }

    public final void setTrailReverse(boolean bl) {
        this.setNotClearRouteOption2Bits(262144L, bl);
    }

    public final void setOptimalRoute(boolean bl) {
        this.setNotClearRouteOption2Bits(524288L, bl);
    }

    private final boolean areRouteOptionBitsSet(long l) {
        return (this.routeOptions & l) == l;
    }

    private final boolean areRouteOption2BitsSet(long l) {
        return (this.routeOptions & 0x80000000L) == 0x80000000L && (this.routeOptions2 & l) == l;
    }

    private final void setRouteOptionBits(long l) {
        this.routeOptions |= l;
    }

    private final boolean areRouteOptionBitsCleared(long l) {
        return (this.routeOptions & (l ^ 0xFFFFFFFFFFFFFFFFL)) == this.routeOptions;
    }

    private final void clearRouteOptionBits(long l) {
        this.routeOptions &= l ^ 0xFFFFFFFFFFFFFFFFL;
    }

    private final boolean areRouteOption2BitsCleared(long l) {
        return (this.routeOptions2 & (l ^ 0xFFFFFFFFFFFFFFFFL)) == 0L;
    }

    private final void clearRouteOption2Bits(long l) {
        this.routeOptions2 &= l ^ 0xFFFFFFFFFFFFFFFFL;
        if (this.routeOptions2 == 0L) {
            this.routeOptions &= 0xFFFFFFFF7FFFFFFFL;
        }
    }

    private final void setRouteOption2Bits(long l) {
        this.routeOptions |= 0x80000000L;
        this.routeOptions2 |= l;
    }

    private final void setNotClearRouteOptionBits(long l, boolean bl) {
        if (bl) {
            this.setRouteOptionBits(l);
        } else {
            this.clearRouteOptionBits(l);
        }
    }

    private final void setNotClearRouteOption2Bits(long l, boolean bl) {
        if (bl) {
            this.setRouteOption2Bits(l);
        } else {
            this.clearRouteOption2Bits(l);
        }
    }

    private final void setAndClearRouteOptionBits(long l) {
        this.setRouteOptionBits(l);
        this.clearRouteOptionBits(0xFL & (l ^ 0xFFFFFFFFFFFFFFFFL));
    }

    private final boolean areRouteOptionBitsSetAndCleared(long l) {
        return this.areRouteOptionBitsSet(l) && this.areRouteOptionBitsCleared(0xFL & (l ^ 0xFFFFFFFFFFFFFFFFL));
    }
}

