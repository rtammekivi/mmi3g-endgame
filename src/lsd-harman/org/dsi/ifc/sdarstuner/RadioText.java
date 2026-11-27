/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sdarstuner;

import java.io.StringWriter;

public class RadioText {
    public short StationNumber;
    public String ShortArtistName;
    public String LongArtistName;
    public String ArtistID;
    public String ShortProgramTitle;
    public String LongProgramTitle;
    public String ProgramID;
    public String Composer;

    public RadioText() {
        this.StationNumber = 0;
        this.ShortArtistName = null;
        this.LongArtistName = null;
        this.ArtistID = null;
        this.ShortProgramTitle = null;
        this.LongProgramTitle = null;
        this.ProgramID = null;
        this.Composer = null;
    }

    public RadioText(short s, String string, String string2, String string3, String string4, String string5, String string6, String string7) {
        this.StationNumber = s;
        this.ShortArtistName = string;
        this.LongArtistName = string2;
        this.ArtistID = string3;
        this.ShortProgramTitle = string4;
        this.LongProgramTitle = string5;
        this.ProgramID = string6;
        this.Composer = string7;
    }

    public short getStationNumber() {
        return this.StationNumber;
    }

    public String getShortArtistName() {
        return this.ShortArtistName;
    }

    public String getLongArtistName() {
        return this.LongArtistName;
    }

    public String getArtistID() {
        return this.ArtistID;
    }

    public String getShortProgramTitle() {
        return this.ShortProgramTitle;
    }

    public String getLongProgramTitle() {
        return this.LongProgramTitle;
    }

    public String getProgramID() {
        return this.ProgramID;
    }

    public String getComposer() {
        return this.Composer;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RadioText(");
        stringWriter.write(String.valueOf(this.StationNumber));
        stringWriter.write(",");
        stringWriter.write(this.ShortArtistName);
        stringWriter.write(",");
        stringWriter.write(this.LongArtistName);
        stringWriter.write(",");
        stringWriter.write(this.ArtistID);
        stringWriter.write(",");
        stringWriter.write(this.ShortProgramTitle);
        stringWriter.write(",");
        stringWriter.write(this.LongProgramTitle);
        stringWriter.write(",");
        stringWriter.write(this.ProgramID);
        stringWriter.write(",");
        stringWriter.write(this.Composer);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

