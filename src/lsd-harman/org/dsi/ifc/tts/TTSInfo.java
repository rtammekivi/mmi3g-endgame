/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tts;

import java.io.StringWriter;

public class TTSInfo {
    public short source;
    public int audioInfo;

    public TTSInfo() {
        this.source = 0;
        this.audioInfo = 0;
    }

    public TTSInfo(short s, int n) {
        this.source = s;
        this.audioInfo = n;
    }

    public short getSource() {
        return this.source;
    }

    public int getAudioInfo() {
        return this.audioInfo;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("TTSInfo(");
        stringWriter.write(String.valueOf(this.source));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.audioInfo));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

