/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mediarecorder;

import java.io.StringWriter;

public class DatabaseSpace {
    public long size;
    public long sizeAvail;
    public long maxEntries;
    public long numEntries;

    public DatabaseSpace() {
        this.size = 0L;
        this.sizeAvail = 0L;
        this.maxEntries = 0L;
        this.numEntries = 0L;
    }

    public DatabaseSpace(long l, long l2, long l3, long l4) {
        this.size = l;
        this.sizeAvail = l2;
        this.maxEntries = l3;
        this.numEntries = l4;
    }

    public long getSize() {
        return this.size;
    }

    public long getSizeAvail() {
        return this.sizeAvail;
    }

    public long getMaxEntries() {
        return this.maxEntries;
    }

    public long getNumEntries() {
        return this.numEntries;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DatabaseSpace(");
        stringWriter.write(String.valueOf(this.size));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.sizeAvail));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.maxEntries));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.numEntries));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

