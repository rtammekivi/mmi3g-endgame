/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import java.io.StringWriter;
import org.dsi.ifc.carclimate.ACDistributionCapabilities;

public class ACCapabilities {
    public int econ;
    public int aircirculation;
    public int rearhandling;
    public int solar;
    public int setupButton;
    public int indirectAirVentilation;
    public int middleExhaustion;
    public int syncMode;
    public ACDistributionCapabilities aCDistributionFront;
    public ACDistributionCapabilities aCDistributionFond;
    public int aCHeater;
    public int aCQuickheater;

    public ACCapabilities() {
        this.econ = 0;
        this.aircirculation = 0;
        this.rearhandling = 0;
        this.solar = 0;
        this.setupButton = 0;
        this.indirectAirVentilation = 0;
        this.middleExhaustion = 0;
        this.syncMode = 0;
        this.aCDistributionFront = null;
        this.aCDistributionFond = null;
        this.aCHeater = 0;
        this.aCQuickheater = 0;
    }

    public ACCapabilities(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, ACDistributionCapabilities aCDistributionCapabilities, ACDistributionCapabilities aCDistributionCapabilities2, int n9, int n10) {
        this.econ = n;
        this.aircirculation = n2;
        this.rearhandling = n3;
        this.solar = n4;
        this.setupButton = n5;
        this.indirectAirVentilation = n6;
        this.middleExhaustion = n7;
        this.syncMode = n8;
        this.aCDistributionFront = aCDistributionCapabilities;
        this.aCDistributionFond = aCDistributionCapabilities2;
        this.aCHeater = n9;
        this.aCQuickheater = n10;
    }

    public int getEcon() {
        return this.econ;
    }

    public int getAircirculation() {
        return this.aircirculation;
    }

    public int getRearhandling() {
        return this.rearhandling;
    }

    public int getSolar() {
        return this.solar;
    }

    public int getSetupButton() {
        return this.setupButton;
    }

    public int getIndirectAirVentilation() {
        return this.indirectAirVentilation;
    }

    public int getMiddleExhaustion() {
        return this.middleExhaustion;
    }

    public int getSyncMode() {
        return this.syncMode;
    }

    public ACDistributionCapabilities getACDistributionFront() {
        return this.aCDistributionFront;
    }

    public ACDistributionCapabilities getACDistributionFond() {
        return this.aCDistributionFond;
    }

    public int getACHeater() {
        return this.aCHeater;
    }

    public int getACQuickheater() {
        return this.aCQuickheater;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ACCapabilities(");
        stringWriter.write(String.valueOf(this.econ));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.aircirculation));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rearhandling));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.solar));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.setupButton));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.indirectAirVentilation));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.middleExhaustion));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.syncMode));
        stringWriter.write(",");
        stringWriter.write(null != this.aCDistributionFront ? this.aCDistributionFront.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(null != this.aCDistributionFond ? this.aCDistributionFond.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.aCHeater));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.aCQuickheater));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

