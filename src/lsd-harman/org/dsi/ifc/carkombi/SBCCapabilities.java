/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SBCCapabilities {
    public int shiftUpIndication;
    public int speedWarning;
    public int bCMenue1;
    public int bCMenue2;

    public SBCCapabilities() {
        this.shiftUpIndication = 0;
        this.speedWarning = 0;
        this.bCMenue1 = 0;
        this.bCMenue2 = 0;
    }

    public SBCCapabilities(int n, int n2, int n3, int n4) {
        this.shiftUpIndication = n;
        this.speedWarning = n2;
        this.bCMenue1 = n3;
        this.bCMenue2 = n4;
    }

    public int getShiftUpIndication() {
        return this.shiftUpIndication;
    }

    public int getSpeedWarning() {
        return this.speedWarning;
    }

    public int getBCMenue1() {
        return this.bCMenue1;
    }

    public int getBCMenue2() {
        return this.bCMenue2;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SBCCapabilities(");
        stringWriter.write(String.valueOf(this.shiftUpIndication));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.speedWarning));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.bCMenue1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.bCMenue2));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

