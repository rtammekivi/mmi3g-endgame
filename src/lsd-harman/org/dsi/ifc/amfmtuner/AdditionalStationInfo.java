/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.amfmtuner;

import java.io.StringWriter;

public class AdditionalStationInfo {
    public boolean digitalAudioPlaying;
    public boolean digitalAudioAvailable;
    public short programPlaying;
    public short programsAvailable;
    public short digitalQuality;
    public String stationName;
    public String artistName;
    public String albumTitle;
    public String songTitle;

    public AdditionalStationInfo() {
        this.digitalAudioPlaying = false;
        this.digitalAudioAvailable = false;
        this.programPlaying = 0;
        this.programsAvailable = 0;
        this.digitalQuality = 0;
        this.stationName = null;
        this.artistName = null;
        this.albumTitle = null;
        this.songTitle = null;
    }

    public AdditionalStationInfo(boolean bl, boolean bl2, short s, short s2, short s3, String string, String string2, String string3, String string4) {
        this.digitalAudioPlaying = bl;
        this.digitalAudioAvailable = bl2;
        this.programPlaying = s;
        this.programsAvailable = s2;
        this.digitalQuality = s3;
        this.stationName = string;
        this.artistName = string2;
        this.albumTitle = string3;
        this.songTitle = string4;
    }

    public boolean isDigitalAudioPlaying() {
        return this.digitalAudioPlaying;
    }

    public boolean isDigitalAudioAvailable() {
        return this.digitalAudioAvailable;
    }

    public short getProgramPlaying() {
        return this.programPlaying;
    }

    public short getProgramsAvailable() {
        return this.programsAvailable;
    }

    public short getDigitalQuality() {
        return this.digitalQuality;
    }

    public String getStationName() {
        return this.stationName;
    }

    public String getArtistName() {
        return this.artistName;
    }

    public String getAlbumTitle() {
        return this.albumTitle;
    }

    public String getSongTitle() {
        return this.songTitle;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("AdditionalStationInfo(");
        stringWriter.write(String.valueOf(this.digitalAudioPlaying));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.digitalAudioAvailable));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.programPlaying));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.programsAvailable));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.digitalQuality));
        stringWriter.write(",");
        stringWriter.write(this.stationName);
        stringWriter.write(",");
        stringWriter.write(this.artistName);
        stringWriter.write(",");
        stringWriter.write(this.albumTitle);
        stringWriter.write(",");
        stringWriter.write(this.songTitle);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

