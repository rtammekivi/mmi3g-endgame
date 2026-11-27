/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.timtuner;

import java.io.StringWriter;

public class TIMRecordingSettings {
    public short numOfRecTimers;
    public boolean enableRecAfterShutdown;

    public TIMRecordingSettings() {
        this.numOfRecTimers = 0;
        this.enableRecAfterShutdown = false;
    }

    public TIMRecordingSettings(short s, boolean bl) {
        this.numOfRecTimers = s;
        this.enableRecAfterShutdown = bl;
    }

    public short getNumOfRecTimers() {
        return this.numOfRecTimers;
    }

    public boolean isEnableRecAfterShutdown() {
        return this.enableRecAfterShutdown;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("TIMRecordingSettings(");
        stringWriter.write(String.valueOf(this.numOfRecTimers));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.enableRecAfterShutdown));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

