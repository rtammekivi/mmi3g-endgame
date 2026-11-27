/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.dabtuner;

import java.io.StringWriter;

public class AudioStatus {
    public long SID;
    public int SCIDI;
    public int DRCStatus;
    public int MusicSpeech;
    public int AudioMode;
    public int DecodingAlgorithm;
    public long AudioBitrate;
    public int OriginalStatus;
    public int CopyrightStatus;
    public int SamplingRate;

    public AudioStatus() {
        this.SID = 0L;
        this.SCIDI = 0;
        this.DRCStatus = 0;
        this.MusicSpeech = 0;
        this.AudioMode = 0;
        this.DecodingAlgorithm = 0;
        this.AudioBitrate = 0L;
        this.OriginalStatus = 0;
        this.CopyrightStatus = 0;
        this.SamplingRate = 0;
    }

    public AudioStatus(long l, int n, int n2, int n3, int n4, int n5, long l2, int n6, int n7, int n8) {
        this.SID = l;
        this.SCIDI = n;
        this.DRCStatus = n2;
        this.MusicSpeech = n3;
        this.AudioMode = n4;
        this.DecodingAlgorithm = n5;
        this.AudioBitrate = l2;
        this.OriginalStatus = n6;
        this.CopyrightStatus = n7;
        this.SamplingRate = n8;
    }

    public long getSID() {
        return this.SID;
    }

    public int getSCIDI() {
        return this.SCIDI;
    }

    public int getDRCStatus() {
        return this.DRCStatus;
    }

    public int getMusicSpeech() {
        return this.MusicSpeech;
    }

    public int getAudioMode() {
        return this.AudioMode;
    }

    public int getDecodingAlgorithm() {
        return this.DecodingAlgorithm;
    }

    public long getAudioBitrate() {
        return this.AudioBitrate;
    }

    public int getOriginalStatus() {
        return this.OriginalStatus;
    }

    public int getCopyrightStatus() {
        return this.CopyrightStatus;
    }

    public int getSamplingRate() {
        return this.SamplingRate;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("AudioStatus(");
        stringWriter.write(String.valueOf(this.SID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SCIDI));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.DRCStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.MusicSpeech));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.AudioMode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.DecodingAlgorithm));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.AudioBitrate));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.OriginalStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.CopyrightStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SamplingRate));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

