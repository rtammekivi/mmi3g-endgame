/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class VicinityDescription {
    public String dummy;

    public VicinityDescription() {
        this.dummy = null;
    }

    public VicinityDescription(String string) {
        this.dummy = string;
    }

    public String getDummy() {
        return this.dummy;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("VicinityDescription(");
        stringWriter.write(this.dummy);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

