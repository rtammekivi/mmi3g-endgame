/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.dabtuner;

import java.io.StringWriter;

public class FrequencyInfo {
    public long Frequency;
    public String Label;

    public FrequencyInfo() {
        this.Frequency = 0L;
        this.Label = null;
    }

    public FrequencyInfo(long l, String string) {
        this.Frequency = l;
        this.Label = string;
    }

    public long getFrequency() {
        return this.Frequency;
    }

    public String getLabel() {
        return this.Label;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("FrequencyInfo(");
        stringWriter.write(String.valueOf(this.Frequency));
        stringWriter.write(",");
        stringWriter.write(this.Label);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

