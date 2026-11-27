/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class NavLaneData {
    public short laneType;
    public byte direction1;
    public boolean multiDirection1;
    public byte direction2;
    public boolean multiDirection2;
    public byte direction3;
    public boolean multiDirection3;
    public byte direction4;
    public boolean multiDirection4;
    public byte direction5;
    public boolean multiDirection5;
    public byte direction6;
    public boolean multiDirection6;
    public short recommendation;
    public short laneshape;

    public NavLaneData() {
        this.laneType = 0;
        this.direction1 = 0;
        this.multiDirection1 = false;
        this.direction2 = 0;
        this.multiDirection2 = false;
        this.direction3 = 0;
        this.multiDirection3 = false;
        this.direction4 = 0;
        this.multiDirection4 = false;
        this.direction5 = 0;
        this.multiDirection5 = false;
        this.direction6 = 0;
        this.multiDirection6 = false;
        this.recommendation = 0;
        this.laneshape = 0;
    }

    public NavLaneData(short s, byte by, boolean bl, byte by2, boolean bl2, byte by3, boolean bl3, byte by4, boolean bl4, byte by5, boolean bl5, byte by6, boolean bl6, short s2, short s3) {
        this.laneType = s;
        this.direction1 = by;
        this.multiDirection1 = bl;
        this.direction2 = by2;
        this.multiDirection2 = bl2;
        this.direction3 = by3;
        this.multiDirection3 = bl3;
        this.direction4 = by4;
        this.multiDirection4 = bl4;
        this.direction5 = by5;
        this.multiDirection5 = bl5;
        this.direction6 = by6;
        this.multiDirection6 = bl6;
        this.recommendation = s2;
        this.laneshape = s3;
    }

    public short getLaneType() {
        return this.laneType;
    }

    public byte getDirection1() {
        return this.direction1;
    }

    public boolean isMultiDirection1() {
        return this.multiDirection1;
    }

    public byte getDirection2() {
        return this.direction2;
    }

    public boolean isMultiDirection2() {
        return this.multiDirection2;
    }

    public byte getDirection3() {
        return this.direction3;
    }

    public boolean isMultiDirection3() {
        return this.multiDirection3;
    }

    public byte getDirection4() {
        return this.direction4;
    }

    public boolean isMultiDirection4() {
        return this.multiDirection4;
    }

    public byte getDirection5() {
        return this.direction5;
    }

    public boolean isMultiDirection5() {
        return this.multiDirection5;
    }

    public byte getDirection6() {
        return this.direction6;
    }

    public boolean isMultiDirection6() {
        return this.multiDirection6;
    }

    public short getRecommendation() {
        return this.recommendation;
    }

    public short getLaneshape() {
        return this.laneshape;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NavLaneData(");
        stringWriter.write(String.valueOf(this.laneType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.direction1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.multiDirection1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.direction2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.multiDirection2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.direction3));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.multiDirection3));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.direction4));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.multiDirection4));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.direction5));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.multiDirection5));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.direction6));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.multiDirection6));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.recommendation));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.laneshape));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

