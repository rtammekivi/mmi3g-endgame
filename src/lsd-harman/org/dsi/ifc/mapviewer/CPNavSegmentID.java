/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import java.io.StringWriter;

public class CPNavSegmentID {
    public int l0;
    public int l1;
    public int l2;
    public int l3;

    public CPNavSegmentID() {
        this.l0 = 0;
        this.l1 = 0;
        this.l2 = 0;
        this.l3 = 0;
    }

    public CPNavSegmentID(int n, int n2, int n3, int n4) {
        this.l0 = n;
        this.l1 = n2;
        this.l2 = n3;
        this.l3 = n4;
    }

    public int getL0() {
        return this.l0;
    }

    public int getL1() {
        return this.l1;
    }

    public int getL2() {
        return this.l2;
    }

    public int getL3() {
        return this.l3;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CPNavSegmentID(");
        stringWriter.write(String.valueOf(this.l0));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.l1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.l2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.l3));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

