/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class DistanceToNextManeuver {
    public boolean showDistance;
    public int distance;
    public boolean showBargraph;
    public int bargraph;

    public DistanceToNextManeuver() {
        this.showDistance = false;
        this.distance = 0;
        this.showBargraph = false;
        this.bargraph = 0;
    }

    public DistanceToNextManeuver(boolean bl, int n, boolean bl2, int n2) {
        this.showDistance = bl;
        this.distance = n;
        this.showBargraph = bl2;
        this.bargraph = n2;
    }

    public boolean isShowDistance() {
        return this.showDistance;
    }

    public int getDistance() {
        return this.distance;
    }

    public boolean isShowBargraph() {
        return this.showBargraph;
    }

    public int getBargraph() {
        return this.bargraph;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DistanceToNextManeuver(");
        stringWriter.write(String.valueOf(this.showDistance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.distance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.showBargraph));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.bargraph));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

