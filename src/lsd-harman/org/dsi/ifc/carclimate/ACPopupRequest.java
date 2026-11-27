/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import java.io.StringWriter;

public class ACPopupRequest {
    public int zoneVl;
    public int zoneVR;
    public int zoneHL;
    public int zoneHR;

    public ACPopupRequest() {
        this.zoneVl = 0;
        this.zoneVR = 0;
        this.zoneHL = 0;
        this.zoneHR = 0;
    }

    public ACPopupRequest(int n, int n2, int n3, int n4) {
        this.zoneVl = n;
        this.zoneVR = n2;
        this.zoneHL = n3;
        this.zoneHR = n4;
    }

    public int getZoneVl() {
        return this.zoneVl;
    }

    public int getZoneVR() {
        return this.zoneVR;
    }

    public int getZoneHL() {
        return this.zoneHL;
    }

    public int getZoneHR() {
        return this.zoneHR;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ACPopupRequest(");
        stringWriter.write(String.valueOf(this.zoneVl));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.zoneVR));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.zoneHL));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.zoneHR));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

