/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.media;

import java.io.StringWriter;

public class AudioStream {
    public int languageCode;
    public int numChannels;
    public int audioCoding;
    public int samplingRate;
    public int audioLanguageExtension;

    public AudioStream() {
        this.languageCode = 0;
        this.numChannels = 0;
        this.audioCoding = 0;
        this.samplingRate = 0;
        this.audioLanguageExtension = 0;
    }

    public AudioStream(int n, int n2, int n3, int n4, int n5) {
        this.languageCode = n;
        this.numChannels = n2;
        this.audioCoding = n3;
        this.samplingRate = n4;
        this.audioLanguageExtension = n5;
    }

    public int getLanguageCode() {
        return this.languageCode;
    }

    public int getNumChannels() {
        return this.numChannels;
    }

    public int getAudioCoding() {
        return this.audioCoding;
    }

    public int getSamplingRate() {
        return this.samplingRate;
    }

    public int getAudioLanguageExtension() {
        return this.audioLanguageExtension;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("AudioStream(");
        stringWriter.write(String.valueOf(this.languageCode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.numChannels));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.audioCoding));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.samplingRate));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.audioLanguageExtension));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

