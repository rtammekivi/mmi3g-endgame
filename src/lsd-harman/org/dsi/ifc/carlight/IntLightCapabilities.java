/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carlight;

import java.io.StringWriter;

public class IntLightCapabilities {
    public int cabinLightStandard;
    public int cabinLightHighway;
    public int cabinLightCity;
    public int cabinLightCockpit;
    public int cabinLightFond;
    public int cabinLightAddOn1;
    public int cabinLightAddOn2;
    public int cabinLightOFF;

    public IntLightCapabilities() {
        this.cabinLightStandard = 0;
        this.cabinLightHighway = 0;
        this.cabinLightCity = 0;
        this.cabinLightCockpit = 0;
        this.cabinLightFond = 0;
        this.cabinLightAddOn1 = 0;
        this.cabinLightAddOn2 = 0;
        this.cabinLightOFF = 0;
    }

    public IntLightCapabilities(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8) {
        this.cabinLightStandard = n;
        this.cabinLightHighway = n2;
        this.cabinLightCity = n3;
        this.cabinLightCockpit = n4;
        this.cabinLightFond = n5;
        this.cabinLightAddOn1 = n6;
        this.cabinLightAddOn2 = n7;
        this.cabinLightOFF = n8;
    }

    public int getCabinLightStandard() {
        return this.cabinLightStandard;
    }

    public int getCabinLightHighway() {
        return this.cabinLightHighway;
    }

    public int getCabinLightCity() {
        return this.cabinLightCity;
    }

    public int getCabinLightCockpit() {
        return this.cabinLightCockpit;
    }

    public int getCabinLightFond() {
        return this.cabinLightFond;
    }

    public int getCabinLightAddOn1() {
        return this.cabinLightAddOn1;
    }

    public int getCabinLightAddOn2() {
        return this.cabinLightAddOn2;
    }

    public int getCabinLightOFF() {
        return this.cabinLightOFF;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("IntLightCapabilities(");
        stringWriter.write(String.valueOf(this.cabinLightStandard));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.cabinLightHighway));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.cabinLightCity));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.cabinLightCockpit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.cabinLightFond));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.cabinLightAddOn1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.cabinLightAddOn2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.cabinLightOFF));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

