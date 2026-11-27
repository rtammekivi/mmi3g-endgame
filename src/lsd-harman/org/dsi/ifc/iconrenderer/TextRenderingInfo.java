/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.iconrenderer;

import java.io.StringWriter;

public class TextRenderingInfo {
    public int fontreference;
    public int fontSize;
    public int fontColor;
    public int deltaX;
    public int deltaY;

    public TextRenderingInfo() {
        this.fontreference = 0;
        this.fontSize = 0;
        this.fontColor = 0;
        this.deltaX = 0;
        this.deltaY = 0;
    }

    public TextRenderingInfo(int n, int n2, int n3, int n4, int n5) {
        this.fontreference = n;
        this.fontSize = n2;
        this.fontColor = n3;
        this.deltaX = n4;
        this.deltaY = n5;
    }

    public int getFontreference() {
        return this.fontreference;
    }

    public int getFontSize() {
        return this.fontSize;
    }

    public int getFontColor() {
        return this.fontColor;
    }

    public int getDeltaX() {
        return this.deltaX;
    }

    public int getDeltaY() {
        return this.deltaY;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("TextRenderingInfo(");
        stringWriter.write(String.valueOf(this.fontreference));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.fontSize));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.fontColor));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.deltaX));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.deltaY));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

