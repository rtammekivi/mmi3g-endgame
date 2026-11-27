/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mediarecorder;

import java.io.StringWriter;

public class MediaInfo {
    public long deviceID;
    public long mediaID;
    public int mediaType;
    public String uniqueMediaID;
    public String name;
    public int flags;

    public MediaInfo() {
        this.deviceID = 0L;
        this.mediaID = 0L;
        this.mediaType = 0;
        this.uniqueMediaID = null;
        this.name = null;
        this.flags = 0;
    }

    public MediaInfo(long l, long l2, int n, String string, String string2, int n2) {
        this.deviceID = l;
        this.mediaID = l2;
        this.mediaType = n;
        this.uniqueMediaID = string;
        this.name = string2;
        this.flags = n2;
    }

    public long getDeviceID() {
        return this.deviceID;
    }

    public long getMediaID() {
        return this.mediaID;
    }

    public int getMediaType() {
        return this.mediaType;
    }

    public String getUniqueMediaID() {
        return this.uniqueMediaID;
    }

    public String getName() {
        return this.name;
    }

    public int getFlags() {
        return this.flags;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("MediaInfo(");
        stringWriter.write(String.valueOf(this.deviceID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.mediaID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.mediaType));
        stringWriter.write(",");
        stringWriter.write(this.uniqueMediaID);
        stringWriter.write(",");
        stringWriter.write(this.name);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.flags));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

