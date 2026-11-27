/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import java.io.StringWriter;

public class CPRect {
    public int kordX;
    public int kordY;
    public int diffX;
    public int diffY;

    public CPRect() {
        this.kordX = 0;
        this.kordY = 0;
        this.diffX = 0;
        this.diffY = 0;
    }

    public CPRect(int n, int n2, int n3, int n4) {
        this.kordX = n;
        this.kordY = n2;
        this.diffX = n3;
        this.diffY = n4;
    }

    public int getKordX() {
        return this.kordX;
    }

    public int getKordY() {
        return this.kordY;
    }

    public int getDiffX() {
        return this.diffX;
    }

    public int getDiffY() {
        return this.diffY;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CPRect(");
        stringWriter.write(String.valueOf(this.kordX));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.kordY));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.diffX));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.diffY));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

