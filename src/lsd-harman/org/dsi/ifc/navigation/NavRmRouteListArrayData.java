/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;
import org.dsi.ifc.navigation.NavRmRouteListData;

public class NavRmRouteListArrayData {
    public int rmId;
    public NavRmRouteListData[] routeList;

    public NavRmRouteListArrayData() {
        this.rmId = 0;
        this.routeList = null;
    }

    public NavRmRouteListArrayData(int n, NavRmRouteListData[] navRmRouteListDataArray) {
        this.rmId = n;
        this.routeList = navRmRouteListDataArray;
    }

    public int getRmId() {
        return this.rmId;
    }

    public NavRmRouteListData[] getRouteList() {
        return this.routeList;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NavRmRouteListArrayData(");
        stringWriter.write(String.valueOf(this.rmId));
        stringWriter.write(",");
        if (null == this.routeList) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.routeList.length; ++i) {
                stringWriter.write(this.routeList[i].toString());
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

