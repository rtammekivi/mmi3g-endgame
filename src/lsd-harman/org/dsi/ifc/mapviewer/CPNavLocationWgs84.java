/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import java.io.StringWriter;

public class CPNavLocationWgs84 {
    public int Longitude;
    public int Latitude;
    public static final int NAV_GPS_TICKS_PER_DEGR = 0xB60B60;
    public static final int NAV_GPS_TICKS_PER_MIN = 198841;
    public static final int NAV_GPS_TICKS_PER_SEC = 3314;

    public CPNavLocationWgs84() {
        this.Longitude = 0;
        this.Latitude = 0;
    }

    public CPNavLocationWgs84(int n, int n2) {
        this.Longitude = n;
        this.Latitude = n2;
    }

    public int getLongitude() {
        return this.Longitude;
    }

    public int getLatitude() {
        return this.Latitude;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CPNavLocationWgs84(");
        stringWriter.write(String.valueOf(this.Longitude));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Latitude));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

