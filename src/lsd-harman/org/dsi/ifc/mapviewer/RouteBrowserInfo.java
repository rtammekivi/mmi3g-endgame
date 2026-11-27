/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import java.io.StringWriter;

public class RouteBrowserInfo {
    public long lengthOfSelectedSegments;
    public String name;

    public RouteBrowserInfo() {
        this.lengthOfSelectedSegments = 0L;
        this.name = null;
    }

    public RouteBrowserInfo(long l, String string) {
        this.lengthOfSelectedSegments = l;
        this.name = string;
    }

    public long getLengthOfSelectedSegments() {
        return this.lengthOfSelectedSegments;
    }

    public String getName() {
        return this.name;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RouteBrowserInfo(");
        stringWriter.write(String.valueOf(this.lengthOfSelectedSegments));
        stringWriter.write(",");
        stringWriter.write(this.name);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

