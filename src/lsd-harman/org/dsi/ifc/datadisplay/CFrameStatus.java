/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.datadisplay;

import java.io.StringWriter;

public class CFrameStatus {
    public int visibility;
    public int reason;

    public CFrameStatus() {
        this.visibility = 0;
        this.reason = 0;
    }

    public CFrameStatus(int n, int n2) {
        this.visibility = n;
        this.reason = n2;
    }

    public int getVisibility() {
        return this.visibility;
    }

    public int getReason() {
        return this.reason;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CFrameStatus(");
        stringWriter.write(String.valueOf(this.visibility));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.reason));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

