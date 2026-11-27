/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tvtuner;

import java.io.StringWriter;

public class ServiceInfo {
    public String name;
    public long id;
    public int tvtype;
    public int normArea;

    public ServiceInfo() {
        this.name = null;
        this.id = 0L;
        this.tvtype = 0;
        this.normArea = 0;
    }

    public ServiceInfo(String string, long l, int n, int n2) {
        this.name = string;
        this.id = l;
        this.tvtype = n;
        this.normArea = n2;
    }

    public String getName() {
        return this.name;
    }

    public long getId() {
        return this.id;
    }

    public int getTvtype() {
        return this.tvtype;
    }

    public int getNormArea() {
        return this.normArea;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ServiceInfo(");
        stringWriter.write(this.name);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.id));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.tvtype));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.normArea));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

