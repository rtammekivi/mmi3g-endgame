/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SClockModus {
    public int clockSource;
    public boolean quarzAvailable;
    public boolean quarzOk;
    public boolean radioClockAvailable;
    public boolean radioReceiveOk;
    public boolean gPSClockAvailable;
    public boolean gPSClockReceiveOk;

    public SClockModus() {
        this.clockSource = 0;
        this.quarzAvailable = false;
        this.quarzOk = false;
        this.radioClockAvailable = false;
        this.radioReceiveOk = false;
        this.gPSClockAvailable = false;
        this.gPSClockReceiveOk = false;
    }

    public SClockModus(int n, boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6) {
        this.clockSource = n;
        this.quarzAvailable = bl;
        this.quarzOk = bl2;
        this.radioClockAvailable = bl3;
        this.radioReceiveOk = bl4;
        this.gPSClockAvailable = bl5;
        this.gPSClockReceiveOk = bl6;
    }

    public int getClockSource() {
        return this.clockSource;
    }

    public boolean isQuarzAvailable() {
        return this.quarzAvailable;
    }

    public boolean isQuarzOk() {
        return this.quarzOk;
    }

    public boolean isRadioClockAvailable() {
        return this.radioClockAvailable;
    }

    public boolean isRadioReceiveOk() {
        return this.radioReceiveOk;
    }

    public boolean isGPSClockAvailable() {
        return this.gPSClockAvailable;
    }

    public boolean isGPSClockReceiveOk() {
        return this.gPSClockReceiveOk;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SClockModus(");
        stringWriter.write(String.valueOf(this.clockSource));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.quarzAvailable));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.quarzOk));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.radioClockAvailable));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.radioReceiveOk));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.gPSClockAvailable));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.gPSClockReceiveOk));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

