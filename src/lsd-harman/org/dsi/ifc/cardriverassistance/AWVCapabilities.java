/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.cardriverassistance;

import java.io.StringWriter;

public class AWVCapabilities {
    public int system;
    public int warning;

    public AWVCapabilities() {
        this.system = 0;
        this.warning = 0;
    }

    public AWVCapabilities(int n, int n2) {
        this.system = n;
        this.warning = n2;
    }

    public int getSystem() {
        return this.system;
    }

    public int getWarning() {
        return this.warning;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("AWVCapabilities(");
        stringWriter.write(String.valueOf(this.system));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.warning));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

