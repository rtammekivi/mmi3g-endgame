/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import java.io.StringWriter;

public class SeatMemory {
    public boolean fPIUserMemory0;
    public boolean fPIUserMemory1;
    public boolean fPIUserMemory2;
    public boolean fPIUserMemory3;
    public boolean radioKeyMemory0;
    public boolean radioKeyMemory1;
    public boolean radioKeyMemory2;
    public boolean radioKeyMemory3;

    public SeatMemory() {
        this.fPIUserMemory0 = false;
        this.fPIUserMemory1 = false;
        this.fPIUserMemory2 = false;
        this.fPIUserMemory3 = false;
        this.radioKeyMemory0 = false;
        this.radioKeyMemory1 = false;
        this.radioKeyMemory2 = false;
        this.radioKeyMemory3 = false;
    }

    public SeatMemory(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8) {
        this.fPIUserMemory0 = bl;
        this.fPIUserMemory1 = bl2;
        this.fPIUserMemory2 = bl3;
        this.fPIUserMemory3 = bl4;
        this.radioKeyMemory0 = bl5;
        this.radioKeyMemory1 = bl6;
        this.radioKeyMemory2 = bl7;
        this.radioKeyMemory3 = bl8;
    }

    public boolean isFPIUserMemory0() {
        return this.fPIUserMemory0;
    }

    public boolean isFPIUserMemory1() {
        return this.fPIUserMemory1;
    }

    public boolean isFPIUserMemory2() {
        return this.fPIUserMemory2;
    }

    public boolean isFPIUserMemory3() {
        return this.fPIUserMemory3;
    }

    public boolean isRadioKeyMemory0() {
        return this.radioKeyMemory0;
    }

    public boolean isRadioKeyMemory1() {
        return this.radioKeyMemory1;
    }

    public boolean isRadioKeyMemory2() {
        return this.radioKeyMemory2;
    }

    public boolean isRadioKeyMemory3() {
        return this.radioKeyMemory3;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SeatMemory(");
        stringWriter.write(String.valueOf(this.fPIUserMemory0));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.fPIUserMemory1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.fPIUserMemory2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.fPIUserMemory3));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.radioKeyMemory0));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.radioKeyMemory1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.radioKeyMemory2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.radioKeyMemory3));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

