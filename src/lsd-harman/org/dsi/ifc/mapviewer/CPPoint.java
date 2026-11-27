/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import java.io.StringWriter;

public class CPPoint {
    public int xPos;
    public int yPos;

    public CPPoint() {
        this.xPos = 0;
        this.yPos = 0;
    }

    public CPPoint(int n, int n2) {
        this.xPos = n;
        this.yPos = n2;
    }

    public int getXPos() {
        return this.xPos;
    }

    public int getYPos() {
        return this.yPos;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CPPoint(");
        stringWriter.write(String.valueOf(this.xPos));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.yPos));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

