/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.media;

import java.io.StringWriter;

public class Playposition {
    public long entryID;
    public int timePosition;

    public Playposition() {
        this.entryID = 0L;
        this.timePosition = 0;
    }

    public Playposition(long l, int n) {
        this.entryID = l;
        this.timePosition = n;
    }

    public long getEntryID() {
        return this.entryID;
    }

    public int getTimePosition() {
        return this.timePosition;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("Playposition(");
        stringWriter.write(String.valueOf(this.entryID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.timePosition));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

