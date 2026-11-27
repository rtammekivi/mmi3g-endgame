/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.swdlprogress;

import java.io.StringWriter;

public class DeviceOverviewProgress {
    public String fileName;
    public byte progress;

    public DeviceOverviewProgress() {
        this.fileName = null;
        this.progress = 0;
    }

    public DeviceOverviewProgress(String string, byte by) {
        this.fileName = string;
        this.progress = by;
    }

    public String getFileName() {
        return this.fileName;
    }

    public byte getProgress() {
        return this.progress;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DeviceOverviewProgress(");
        stringWriter.write(this.fileName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.progress));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

