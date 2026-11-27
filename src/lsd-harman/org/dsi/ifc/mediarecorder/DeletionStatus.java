/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mediarecorder;

import java.io.StringWriter;
import org.dsi.ifc.mediarecorder.ListEntry;

public class DeletionStatus {
    public ListEntry entry;
    public int status;

    public DeletionStatus() {
        this.entry = null;
        this.status = 0;
    }

    public DeletionStatus(ListEntry listEntry, int n) {
        this.entry = listEntry;
        this.status = n;
    }

    public ListEntry getEntry() {
        return this.entry;
    }

    public int getStatus() {
        return this.status;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DeletionStatus(");
        stringWriter.write(null != this.entry ? this.entry.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.status));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

