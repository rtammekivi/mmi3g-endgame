/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.browser;

import java.io.StringWriter;

public class Medium {
    public int id;
    public int mediumType;
    public String name;
    public boolean updateMedium;
    public int mediumState;

    public Medium() {
        this.id = 0;
        this.mediumType = 0;
        this.name = null;
        this.updateMedium = false;
        this.mediumState = 0;
    }

    public Medium(int n, int n2, String string, boolean bl, int n3) {
        this.id = n;
        this.mediumType = n2;
        this.name = string;
        this.updateMedium = bl;
        this.mediumState = n3;
    }

    public int getId() {
        return this.id;
    }

    public int getMediumType() {
        return this.mediumType;
    }

    public String getName() {
        return this.name;
    }

    public boolean isUpdateMedium() {
        return this.updateMedium;
    }

    public int getMediumState() {
        return this.mediumState;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("Medium(");
        stringWriter.write(String.valueOf(this.id));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.mediumType));
        stringWriter.write(",");
        stringWriter.write(this.name);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.updateMedium));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.mediumState));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

