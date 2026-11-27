/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class PosPosition {
    public int longitude;
    public int latitude;
    public int heading;
    public int speed;
    public int reliability;
    public static final int RELIABLILITY_BIT_CALIBRATED = 256;
    public static final int RELIABLILITY_BIT_MATCHED_TO_DIGITAL_MAP = 512;
    public static final int RELIABLILITY_BIT_INSIDE_DIGITIZED_AREA = 2048;

    public PosPosition() {
        this.longitude = 0;
        this.latitude = 0;
        this.heading = 0;
        this.speed = 0;
        this.reliability = 0;
    }

    public PosPosition(int n, int n2, int n3, int n4, int n5) {
        this.longitude = n;
        this.latitude = n2;
        this.heading = n3;
        this.speed = n4;
        this.reliability = n5;
    }

    public int getLongitude() {
        return this.longitude;
    }

    public int getLatitude() {
        return this.latitude;
    }

    public int getHeading() {
        return this.heading;
    }

    public int getSpeed() {
        return this.speed;
    }

    public int getReliability() {
        return this.reliability;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("PosPosition(");
        stringWriter.write(String.valueOf(this.longitude));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.latitude));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.heading));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.speed));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.reliability));
        stringWriter.write(")");
        return stringWriter.toString();
    }

    public final boolean isCalibrated() {
        return (this.reliability & 0x100) > 0;
    }

    public final boolean isMatchedToDigitalMap() {
        return (this.reliability & 0x200) > 0;
    }

    public final boolean isInsideDigitizedArea() {
        return (this.reliability & 0x800) > 0;
    }
}

