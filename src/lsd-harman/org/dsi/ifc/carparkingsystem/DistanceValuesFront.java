/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carparkingsystem;

import java.io.StringWriter;

public class DistanceValuesFront {
    public int distanceLeft;
    public int distanceMiddleLeft;
    public int distanceMiddleRight;
    public int distanceRight;

    public DistanceValuesFront() {
        this.distanceLeft = 0;
        this.distanceMiddleLeft = 0;
        this.distanceMiddleRight = 0;
        this.distanceRight = 0;
    }

    public DistanceValuesFront(int n, int n2, int n3, int n4) {
        this.distanceLeft = n;
        this.distanceMiddleLeft = n2;
        this.distanceMiddleRight = n3;
        this.distanceRight = n4;
    }

    public int getDistanceLeft() {
        return this.distanceLeft;
    }

    public int getDistanceMiddleLeft() {
        return this.distanceMiddleLeft;
    }

    public int getDistanceMiddleRight() {
        return this.distanceMiddleRight;
    }

    public int getDistanceRight() {
        return this.distanceRight;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DistanceValuesFront(");
        stringWriter.write(String.valueOf(this.distanceLeft));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.distanceMiddleLeft));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.distanceMiddleRight));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.distanceRight));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

