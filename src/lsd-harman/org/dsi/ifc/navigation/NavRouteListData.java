/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class NavRouteListData {
    public int startDistance;
    public int endDistance;
    public int remainingTravelTime;
    public String streetname;
    public boolean isIpd;

    public NavRouteListData() {
        this.startDistance = 0;
        this.endDistance = 0;
        this.remainingTravelTime = 0;
        this.streetname = null;
        this.isIpd = false;
    }

    public NavRouteListData(int n, int n2, int n3, String string, boolean bl) {
        this.startDistance = n;
        this.endDistance = n2;
        this.remainingTravelTime = n3;
        this.streetname = string;
        this.isIpd = bl;
    }

    public int getStartDistance() {
        return this.startDistance;
    }

    public int getEndDistance() {
        return this.endDistance;
    }

    public int getRemainingTravelTime() {
        return this.remainingTravelTime;
    }

    public String getStreetname() {
        return this.streetname;
    }

    public boolean isIsIpd() {
        return this.isIpd;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NavRouteListData(");
        stringWriter.write(String.valueOf(this.startDistance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.endDistance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.remainingTravelTime));
        stringWriter.write(",");
        stringWriter.write(this.streetname);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.isIpd));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

