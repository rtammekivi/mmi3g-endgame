/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SBCWarningSpeed {
    public boolean speedWarningState;
    public int speedWarningUnit;
    public short speedWarning;

    public SBCWarningSpeed() {
        this.speedWarningState = false;
        this.speedWarningUnit = 0;
        this.speedWarning = 0;
    }

    public SBCWarningSpeed(boolean bl, int n, short s) {
        this.speedWarningState = bl;
        this.speedWarningUnit = n;
        this.speedWarning = s;
    }

    public boolean isSpeedWarningState() {
        return this.speedWarningState;
    }

    public int getSpeedWarningUnit() {
        return this.speedWarningUnit;
    }

    public short getSpeedWarning() {
        return this.speedWarning;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SBCWarningSpeed(");
        stringWriter.write(String.valueOf(this.speedWarningState));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.speedWarningUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.speedWarning));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

