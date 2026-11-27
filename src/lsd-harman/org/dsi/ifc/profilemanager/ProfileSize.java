/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.profilemanager;

import java.io.StringWriter;

public class ProfileSize {
    public long num;
    public long size;

    public ProfileSize() {
        this.num = 0L;
        this.size = 0L;
    }

    public ProfileSize(long l, long l2) {
        this.num = l;
        this.size = l2;
    }

    public long getNum() {
        return this.num;
    }

    public long getSize() {
        return this.size;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ProfileSize(");
        stringWriter.write(String.valueOf(this.num));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.size));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

