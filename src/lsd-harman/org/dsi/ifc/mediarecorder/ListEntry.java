/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mediarecorder;

import java.io.StringWriter;

public class ListEntry {
    public long entryID;
    public String filename;
    public String title;
    public int contentType;
    public int secLength;
    public int flags;

    public ListEntry() {
        this.entryID = 0L;
        this.filename = null;
        this.title = null;
        this.contentType = 0;
        this.secLength = 0;
        this.flags = 0;
    }

    public ListEntry(long l, String string, String string2, int n, int n2, int n3) {
        this.entryID = l;
        this.filename = string;
        this.title = string2;
        this.contentType = n;
        this.secLength = n2;
        this.flags = n3;
    }

    public long getEntryID() {
        return this.entryID;
    }

    public String getFilename() {
        return this.filename;
    }

    public String getTitle() {
        return this.title;
    }

    public int getContentType() {
        return this.contentType;
    }

    public int getSecLength() {
        return this.secLength;
    }

    public int getFlags() {
        return this.flags;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ListEntry(");
        stringWriter.write(String.valueOf(this.entryID));
        stringWriter.write(",");
        stringWriter.write(this.filename);
        stringWriter.write(",");
        stringWriter.write(this.title);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.contentType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.secLength));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.flags));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

