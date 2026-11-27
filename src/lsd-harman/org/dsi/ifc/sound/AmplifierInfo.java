/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class AmplifierInfo {
    public int Amplifier;
    public boolean MU_Headphone1;
    public boolean MU_Headphone2;
    public boolean RU_Headphone1;
    public boolean RU_Headphone2;
    public boolean RSE_Headphone1;
    public boolean RSE_Headphone2;

    public AmplifierInfo() {
        this.Amplifier = 0;
        this.MU_Headphone1 = false;
        this.MU_Headphone2 = false;
        this.RU_Headphone1 = false;
        this.RU_Headphone2 = false;
        this.RSE_Headphone1 = false;
        this.RSE_Headphone2 = false;
    }

    public AmplifierInfo(int n, boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6) {
        this.Amplifier = n;
        this.MU_Headphone1 = bl;
        this.MU_Headphone2 = bl2;
        this.RU_Headphone1 = bl3;
        this.RU_Headphone2 = bl4;
        this.RSE_Headphone1 = bl5;
        this.RSE_Headphone2 = bl6;
    }

    public int getAmplifier() {
        return this.Amplifier;
    }

    public boolean isMU_Headphone1() {
        return this.MU_Headphone1;
    }

    public boolean isMU_Headphone2() {
        return this.MU_Headphone2;
    }

    public boolean isRU_Headphone1() {
        return this.RU_Headphone1;
    }

    public boolean isRU_Headphone2() {
        return this.RU_Headphone2;
    }

    public boolean isRSE_Headphone1() {
        return this.RSE_Headphone1;
    }

    public boolean isRSE_Headphone2() {
        return this.RSE_Headphone2;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("AmplifierInfo(");
        stringWriter.write(String.valueOf(this.Amplifier));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.MU_Headphone1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.MU_Headphone2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.RU_Headphone1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.RU_Headphone2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.RSE_Headphone1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.RSE_Headphone2));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

