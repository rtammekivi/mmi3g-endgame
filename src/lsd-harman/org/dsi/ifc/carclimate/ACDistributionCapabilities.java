/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import java.io.StringWriter;

public class ACDistributionCapabilities {
    public boolean airDistribution_Auto;
    public boolean airDistribution_UP_DOWN;
    public boolean airDistribution_UP;
    public boolean airDistribution_UP_MIDDLE;
    public boolean airDistribution_MIDDLE;
    public boolean airDistribution_MIDDLE_DOWN;
    public boolean airDistribution_DOWN;
    public boolean airDistribution_All;

    public ACDistributionCapabilities() {
        this.airDistribution_Auto = false;
        this.airDistribution_UP_DOWN = false;
        this.airDistribution_UP = false;
        this.airDistribution_UP_MIDDLE = false;
        this.airDistribution_MIDDLE = false;
        this.airDistribution_MIDDLE_DOWN = false;
        this.airDistribution_DOWN = false;
        this.airDistribution_All = false;
    }

    public ACDistributionCapabilities(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8) {
        this.airDistribution_Auto = bl;
        this.airDistribution_UP_DOWN = bl2;
        this.airDistribution_UP = bl3;
        this.airDistribution_UP_MIDDLE = bl4;
        this.airDistribution_MIDDLE = bl5;
        this.airDistribution_MIDDLE_DOWN = bl6;
        this.airDistribution_DOWN = bl7;
        this.airDistribution_All = bl8;
    }

    public boolean isAirDistribution_Auto() {
        return this.airDistribution_Auto;
    }

    public boolean isAirDistribution_UP_DOWN() {
        return this.airDistribution_UP_DOWN;
    }

    public boolean isAirDistribution_UP() {
        return this.airDistribution_UP;
    }

    public boolean isAirDistribution_UP_MIDDLE() {
        return this.airDistribution_UP_MIDDLE;
    }

    public boolean isAirDistribution_MIDDLE() {
        return this.airDistribution_MIDDLE;
    }

    public boolean isAirDistribution_MIDDLE_DOWN() {
        return this.airDistribution_MIDDLE_DOWN;
    }

    public boolean isAirDistribution_DOWN() {
        return this.airDistribution_DOWN;
    }

    public boolean isAirDistribution_All() {
        return this.airDistribution_All;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ACDistributionCapabilities(");
        stringWriter.write(String.valueOf(this.airDistribution_Auto));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.airDistribution_UP_DOWN));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.airDistribution_UP));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.airDistribution_UP_MIDDLE));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.airDistribution_MIDDLE));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.airDistribution_MIDDLE_DOWN));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.airDistribution_DOWN));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.airDistribution_All));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

