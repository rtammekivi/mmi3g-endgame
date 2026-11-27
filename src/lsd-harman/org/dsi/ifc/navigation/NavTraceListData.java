/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class NavTraceListData {
    public long traceID;
    public String name;

    public NavTraceListData() {
        this.traceID = 0L;
        this.name = null;
    }

    public NavTraceListData(long l, String string) {
        this.traceID = l;
        this.name = string;
    }

    public long getTraceID() {
        return this.traceID;
    }

    public String getName() {
        return this.name;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NavTraceListData(");
        stringWriter.write(String.valueOf(this.traceID));
        stringWriter.write(",");
        stringWriter.write(this.name);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

