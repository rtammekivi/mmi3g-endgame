/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.amfmtuner;

import java.io.StringWriter;

public class Station {
    public String name;
    public long frequency;
    public int pi;
    public short receptionQuality;
    public short ptyCode;
    public int waveband;
    public boolean rds;
    public boolean tp;
    public boolean ta;
    public boolean tmc;
    public boolean scrollingPS;
    public boolean hd;

    public Station() {
        this.name = null;
        this.frequency = 0L;
        this.pi = 0;
        this.receptionQuality = 0;
        this.ptyCode = 0;
        this.waveband = 0;
        this.rds = false;
        this.tp = false;
        this.ta = false;
        this.tmc = false;
        this.scrollingPS = false;
        this.hd = false;
    }

    public Station(String string, long l, int n, short s, short s2, int n2, boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6) {
        this.name = string;
        this.frequency = l;
        this.pi = n;
        this.receptionQuality = s;
        this.ptyCode = s2;
        this.waveband = n2;
        this.rds = bl;
        this.tp = bl2;
        this.ta = bl3;
        this.tmc = bl4;
        this.scrollingPS = bl5;
        this.hd = bl6;
    }

    public String getName() {
        return this.name;
    }

    public long getFrequency() {
        return this.frequency;
    }

    public int getPi() {
        return this.pi;
    }

    public short getReceptionQuality() {
        return this.receptionQuality;
    }

    public short getPtyCode() {
        return this.ptyCode;
    }

    public int getWaveband() {
        return this.waveband;
    }

    public boolean isRds() {
        return this.rds;
    }

    public boolean isTp() {
        return this.tp;
    }

    public boolean isTa() {
        return this.ta;
    }

    public boolean isTmc() {
        return this.tmc;
    }

    public boolean isScrollingPS() {
        return this.scrollingPS;
    }

    public boolean isHd() {
        return this.hd;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("Station(");
        stringWriter.write(this.name);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.frequency));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.pi));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.receptionQuality));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ptyCode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.waveband));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rds));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.tp));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ta));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.tmc));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.scrollingPS));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.hd));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

