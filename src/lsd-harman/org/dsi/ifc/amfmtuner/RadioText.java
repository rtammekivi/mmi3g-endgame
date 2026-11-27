/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.amfmtuner;

import java.io.StringWriter;

public class RadioText {
    public int pi;
    public String text;

    public RadioText() {
        this.pi = 0;
        this.text = null;
    }

    public RadioText(int n, String string) {
        this.pi = n;
        this.text = string;
    }

    public int getPi() {
        return this.pi;
    }

    public String getText() {
        return this.text;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RadioText(");
        stringWriter.write(String.valueOf(this.pi));
        stringWriter.write(",");
        stringWriter.write(this.text);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

