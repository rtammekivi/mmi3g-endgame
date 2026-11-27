/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class NavRmRouteListData {
    public long routeId;
    public String name;

    public NavRmRouteListData() {
        this.routeId = 0L;
        this.name = null;
    }

    public NavRmRouteListData(long l, String string) {
        this.routeId = l;
        this.name = string;
    }

    public long getRouteId() {
        return this.routeId;
    }

    public String getName() {
        return this.name;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NavRmRouteListData(");
        stringWriter.write(String.valueOf(this.routeId));
        stringWriter.write(",");
        stringWriter.write(this.name);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

