/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mediarecorder;

import java.io.StringWriter;

public class RecordingLength {
    public long secondsElapsed;
    public long secondsRemaining;

    public RecordingLength() {
        this.secondsElapsed = 0L;
        this.secondsRemaining = 0L;
    }

    public RecordingLength(long l, long l2) {
        this.secondsElapsed = l;
        this.secondsRemaining = l2;
    }

    public long getSecondsElapsed() {
        return this.secondsElapsed;
    }

    public long getSecondsRemaining() {
        return this.secondsRemaining;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RecordingLength(");
        stringWriter.write(String.valueOf(this.secondsElapsed));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.secondsRemaining));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

