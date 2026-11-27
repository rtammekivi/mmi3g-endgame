/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import java.io.StringWriter;

public class CPMapFlag {
    public int geoX;
    public int geoY;
    public int styleIndex;
    public long handle;

    public CPMapFlag() {
        this.geoX = 0;
        this.geoY = 0;
        this.styleIndex = 0;
        this.handle = 0L;
    }

    public CPMapFlag(int n, int n2, int n3, long l) {
        this.geoX = n;
        this.geoY = n2;
        this.styleIndex = n3;
        this.handle = l;
    }

    public int getGeoX() {
        return this.geoX;
    }

    public int getGeoY() {
        return this.geoY;
    }

    public int getStyleIndex() {
        return this.styleIndex;
    }

    public long getHandle() {
        return this.handle;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CPMapFlag(");
        stringWriter.write(String.valueOf(this.geoX));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.geoY));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.styleIndex));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.handle));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

