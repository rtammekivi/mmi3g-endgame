/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.swdlselection;

import java.io.StringWriter;

public class LameClient {
    public String deviceId;
    public int mostId;

    public LameClient() {
        this.deviceId = null;
        this.mostId = 0;
    }

    public LameClient(String string, int n) {
        this.deviceId = string;
        this.mostId = n;
    }

    public String getDeviceId() {
        return this.deviceId;
    }

    public int getMostId() {
        return this.mostId;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("LameClient(");
        stringWriter.write(this.deviceId);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.mostId));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

