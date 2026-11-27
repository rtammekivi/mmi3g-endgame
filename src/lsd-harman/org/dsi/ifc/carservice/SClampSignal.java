/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carservice;

import java.io.StringWriter;

public class SClampSignal {
    public boolean clamp_S;
    public boolean clamp_15;
    public boolean clamp_x;
    public boolean clamp_50;

    public SClampSignal() {
        this.clamp_S = false;
        this.clamp_15 = false;
        this.clamp_x = false;
        this.clamp_50 = false;
    }

    public SClampSignal(boolean bl, boolean bl2, boolean bl3, boolean bl4) {
        this.clamp_S = bl;
        this.clamp_15 = bl2;
        this.clamp_x = bl3;
        this.clamp_50 = bl4;
    }

    public boolean isClamp_S() {
        return this.clamp_S;
    }

    public boolean isClamp_15() {
        return this.clamp_15;
    }

    public boolean isClamp_x() {
        return this.clamp_x;
    }

    public boolean isClamp_50() {
        return this.clamp_50;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SClampSignal(");
        stringWriter.write(String.valueOf(this.clamp_S));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clamp_15));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clamp_x));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clamp_50));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

