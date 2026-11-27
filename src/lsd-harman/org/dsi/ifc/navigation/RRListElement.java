/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class RRListElement {
    public long id;
    public long flag;
    public String title;

    public RRListElement() {
        this.id = 0L;
        this.flag = 0L;
        this.title = null;
    }

    public RRListElement(long l, long l2, String string) {
        this.id = l;
        this.flag = l2;
        this.title = string;
    }

    public long getId() {
        return this.id;
    }

    public long getFlag() {
        return this.flag;
    }

    public String getTitle() {
        return this.title;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RRListElement(");
        stringWriter.write(String.valueOf(this.id));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.flag));
        stringWriter.write(",");
        stringWriter.write(this.title);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

