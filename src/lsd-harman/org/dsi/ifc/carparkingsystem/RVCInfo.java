/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carparkingsystem;

import java.io.StringWriter;

public class RVCInfo {
    public boolean trailerHitched;
    public boolean trunkOpen;
    public boolean speedToHigh;

    public RVCInfo() {
        this.trailerHitched = false;
        this.trunkOpen = false;
        this.speedToHigh = false;
    }

    public RVCInfo(boolean bl, boolean bl2, boolean bl3) {
        this.trailerHitched = bl;
        this.trunkOpen = bl2;
        this.speedToHigh = bl3;
    }

    public boolean isTrailerHitched() {
        return this.trailerHitched;
    }

    public boolean isTrunkOpen() {
        return this.trunkOpen;
    }

    public boolean isSpeedToHigh() {
        return this.speedToHigh;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RVCInfo(");
        stringWriter.write(String.valueOf(this.trailerHitched));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.trunkOpen));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.speedToHigh));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

