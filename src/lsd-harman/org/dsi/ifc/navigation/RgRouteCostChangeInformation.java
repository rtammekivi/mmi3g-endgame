/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.NavRectangle;

public class RgRouteCostChangeInformation {
    public CalculatedRouteListElement OldRoute;
    public CalculatedRouteListElement NewRoute;
    public int TmcMsgId;
    public NavRectangle BoundingRectangle;

    public RgRouteCostChangeInformation() {
        this.OldRoute = null;
        this.NewRoute = null;
        this.TmcMsgId = 0;
        this.BoundingRectangle = null;
    }

    public RgRouteCostChangeInformation(CalculatedRouteListElement calculatedRouteListElement, CalculatedRouteListElement calculatedRouteListElement2, int n, NavRectangle navRectangle) {
        this.OldRoute = calculatedRouteListElement;
        this.NewRoute = calculatedRouteListElement2;
        this.TmcMsgId = n;
        this.BoundingRectangle = navRectangle;
    }

    public CalculatedRouteListElement getOldRoute() {
        return this.OldRoute;
    }

    public CalculatedRouteListElement getNewRoute() {
        return this.NewRoute;
    }

    public int getTmcMsgId() {
        return this.TmcMsgId;
    }

    public NavRectangle getBoundingRectangle() {
        return this.BoundingRectangle;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RgRouteCostChangeInformation(");
        stringWriter.write(null != this.OldRoute ? this.OldRoute.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(null != this.NewRoute ? this.NewRoute.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.TmcMsgId));
        stringWriter.write(",");
        stringWriter.write(null != this.BoundingRectangle ? this.BoundingRectangle.toString() : "<null>");
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

