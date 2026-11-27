/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.RouteOptions;

public class RouteDestination {
    public Location RouteLocation;
    public RouteOptions routeOptions;
    public int destinationType;

    public RouteDestination() {
        this.RouteLocation = null;
        this.routeOptions = null;
        this.destinationType = 0;
    }

    public RouteDestination(Location location, RouteOptions routeOptions, int n) {
        this.RouteLocation = location;
        this.routeOptions = routeOptions;
        this.destinationType = n;
    }

    public Location getRouteLocation() {
        return this.RouteLocation;
    }

    public RouteOptions getRouteOptions() {
        return this.routeOptions;
    }

    public int getDestinationType() {
        return this.destinationType;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RouteDestination(");
        stringWriter.write(null != this.RouteLocation ? this.RouteLocation.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(null != this.routeOptions ? this.routeOptions.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.destinationType));
        stringWriter.write(")");
        return stringWriter.toString();
    }

    public RouteDestination(Location location, RouteOptions routeOptions) {
        this.RouteLocation = location;
        this.routeOptions = routeOptions;
        this.destinationType = 0;
    }

    public void setRouteLocation(Location location) {
        this.RouteLocation = location;
    }

    public void setRouteOptions(RouteOptions routeOptions) {
        this.routeOptions = routeOptions;
    }

    public void setDestinationType(int n) {
        this.destinationType = n;
    }
}

