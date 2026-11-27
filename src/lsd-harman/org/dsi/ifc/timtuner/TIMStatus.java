/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.timtuner;

import java.io.StringWriter;

public class TIMStatus {
    public int status;
    public int timePosition;

    public TIMStatus() {
        this.status = 0;
        this.timePosition = 0;
    }

    public TIMStatus(int n, int n2) {
        this.status = n;
        this.timePosition = n2;
    }

    public int getStatus() {
        return this.status;
    }

    public int getTimePosition() {
        return this.timePosition;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("TIMStatus(");
        stringWriter.write(String.valueOf(this.status));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.timePosition));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

