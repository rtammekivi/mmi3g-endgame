/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;
import org.dsi.ifc.navigation.Location;

public class NavPoiInfo {
    public long distance;
    public long remainingTime;
    public Location[] poiLocations;

    public NavPoiInfo() {
        this.distance = 0L;
        this.remainingTime = 0L;
        this.poiLocations = null;
    }

    public NavPoiInfo(long l, long l2, Location[] locationArray) {
        this.distance = l;
        this.remainingTime = l2;
        this.poiLocations = locationArray;
    }

    public long getDistance() {
        return this.distance;
    }

    public long getRemainingTime() {
        return this.remainingTime;
    }

    public Location[] getPoiLocations() {
        return this.poiLocations;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NavPoiInfo(");
        stringWriter.write(String.valueOf(this.distance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.remainingTime));
        stringWriter.write(",");
        if (null == this.poiLocations) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.poiLocations.length; ++i) {
                stringWriter.write(this.poiLocations[i].toString());
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

