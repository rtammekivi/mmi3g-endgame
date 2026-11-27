/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.media;

import java.io.StringWriter;

public class EntryInfo {
    public long entryID;
    public String filename;
    public int contentType;
    public String title;
    public long trackNo;
    public long numTracks;
    public String album;
    public String artist;
    public String genre;
    public String year;
    public String comments;
    public long playtime;
    public long avgBitrate;
    public long samplingrate;
    public int rating;

    public EntryInfo() {
        this.entryID = 0L;
        this.filename = null;
        this.contentType = 0;
        this.title = null;
        this.trackNo = 0L;
        this.numTracks = 0L;
        this.album = null;
        this.artist = null;
        this.genre = null;
        this.year = null;
        this.comments = null;
        this.playtime = 0L;
        this.avgBitrate = 0L;
        this.samplingrate = 0L;
        this.rating = 0;
    }

    public EntryInfo(long l, String string, int n, String string2, long l2, long l3, String string3, String string4, String string5, String string6, String string7, long l4, long l5, long l6, int n2) {
        this.entryID = l;
        this.filename = string;
        this.contentType = n;
        this.title = string2;
        this.trackNo = l2;
        this.numTracks = l3;
        this.album = string3;
        this.artist = string4;
        this.genre = string5;
        this.year = string6;
        this.comments = string7;
        this.playtime = l4;
        this.avgBitrate = l5;
        this.samplingrate = l6;
        this.rating = n2;
    }

    public long getEntryID() {
        return this.entryID;
    }

    public String getFilename() {
        return this.filename;
    }

    public int getContentType() {
        return this.contentType;
    }

    public String getTitle() {
        return this.title;
    }

    public long getTrackNo() {
        return this.trackNo;
    }

    public long getNumTracks() {
        return this.numTracks;
    }

    public String getAlbum() {
        return this.album;
    }

    public String getArtist() {
        return this.artist;
    }

    public String getGenre() {
        return this.genre;
    }

    public String getYear() {
        return this.year;
    }

    public String getComments() {
        return this.comments;
    }

    public long getPlaytime() {
        return this.playtime;
    }

    public long getAvgBitrate() {
        return this.avgBitrate;
    }

    public long getSamplingrate() {
        return this.samplingrate;
    }

    public int getRating() {
        return this.rating;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("EntryInfo(");
        stringWriter.write(String.valueOf(this.entryID));
        stringWriter.write(",");
        stringWriter.write(this.filename);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.contentType));
        stringWriter.write(",");
        stringWriter.write(this.title);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.trackNo));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.numTracks));
        stringWriter.write(",");
        stringWriter.write(this.album);
        stringWriter.write(",");
        stringWriter.write(this.artist);
        stringWriter.write(",");
        stringWriter.write(this.genre);
        stringWriter.write(",");
        stringWriter.write(this.year);
        stringWriter.write(",");
        stringWriter.write(this.comments);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.playtime));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.avgBitrate));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.samplingrate));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rating));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

