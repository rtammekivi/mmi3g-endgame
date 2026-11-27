/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;
import org.dsi.ifc.navigation.RouteDestination;

public class Route {
    public RouteDestination[] routelist;
    public String routename;
    public long routeID;
    public long indexOfCurrentDestination;
    private static final int UNDEFINED_ROUTEID = -1;

    public Route() {
        this.routelist = null;
        this.routename = null;
        this.routeID = 0L;
        this.indexOfCurrentDestination = 0L;
    }

    public Route(RouteDestination[] routeDestinationArray, String string, long l, long l2) {
        this.routelist = routeDestinationArray;
        this.routename = string;
        this.routeID = l;
        this.indexOfCurrentDestination = l2;
    }

    public RouteDestination[] getRoutelist() {
        return this.routelist;
    }

    public String getRoutename() {
        return this.routename;
    }

    public long getRouteID() {
        return this.routeID;
    }

    public long getIndexOfCurrentDestination() {
        return this.indexOfCurrentDestination;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("Route(");
        if (null == this.routelist) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.routelist.length; ++i) {
                stringWriter.write(this.routelist[i].toString());
            }
        }
        stringWriter.write(",");
        stringWriter.write(this.routename);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.routeID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.indexOfCurrentDestination));
        stringWriter.write(")");
        return stringWriter.toString();
    }

    public Route(RouteDestination[] routeDestinationArray) {
        this(routeDestinationArray, null, -1L, 0L);
        this.correctDestinationType();
    }

    public Route(RouteDestination[] routeDestinationArray, String string) {
        this(routeDestinationArray, string, -1L, 0L);
        this.correctDestinationType();
    }

    public void deleteAllStopovers() {
        if (this.routelist == null || this.routelist.length <= 1) {
            return;
        }
        this.routelist = new RouteDestination[]{this.routelist[this.routelist.length - 1]};
    }

    public void addDestinationAtPosition(RouteDestination routeDestination, int n) throws ArrayIndexOutOfBoundsException {
        if (this.routelist == null && n != 0 || this.routelist != null && (n < 0 || n > this.routelist.length)) {
            throw new ArrayIndexOutOfBoundsException(n);
        }
        if (this.routelist == null && n == 0) {
            this.routelist = new RouteDestination[]{routeDestination};
            this.correctDestinationType();
            return;
        }
        RouteDestination[] routeDestinationArray = new RouteDestination[this.routelist.length + 1];
        System.arraycopy((Object)this.routelist, 0, (Object)routeDestinationArray, 0, n);
        System.arraycopy((Object)this.routelist, n, (Object)routeDestinationArray, n + 1, this.routelist.length - n);
        routeDestinationArray[n] = routeDestination;
        this.routelist = routeDestinationArray;
        this.correctDestinationType();
    }

    public void deleteDestinationAtPosition(int n) throws ArrayIndexOutOfBoundsException {
        if (this.routelist == null || n < 0 || n >= this.routelist.length) {
            throw new ArrayIndexOutOfBoundsException(n);
        }
        RouteDestination[] routeDestinationArray = new RouteDestination[this.routelist.length - 1];
        System.arraycopy((Object)this.routelist, 0, (Object)routeDestinationArray, 0, n);
        System.arraycopy((Object)this.routelist, n + 1, (Object)routeDestinationArray, n, this.routelist.length - n - 1);
        this.routelist = routeDestinationArray;
        this.correctDestinationType();
    }

    public void moveDestination(int n, int n2) throws ArrayIndexOutOfBoundsException {
        RouteDestination routeDestination = this.getDestinationAtPosition(n);
        this.deleteDestinationAtPosition(n);
        this.addDestinationAtPosition(routeDestination, n2);
    }

    public void replaceDestinationAtPosition(RouteDestination routeDestination, int n) throws ArrayIndexOutOfBoundsException {
        if (this.routelist == null || n < 0 || n >= this.routelist.length) {
            throw new ArrayIndexOutOfBoundsException(n);
        }
        this.routelist[n] = routeDestination;
        this.correctDestinationType();
    }

    public RouteDestination getDestinationAtPosition(int n) throws ArrayIndexOutOfBoundsException {
        if (this.routelist == null || n < 0 || n >= this.routelist.length) {
            throw new ArrayIndexOutOfBoundsException(n);
        }
        return this.routelist[n];
    }

    private void correctDestinationType() {
        if (this.routelist == null || this.routelist.length == 0) {
            return;
        }
        if (this.routelist[this.routelist.length - 1].getDestinationType() == 2) {
            this.routelist[this.routelist.length - 1].setDestinationType(1);
        }
    }

    public void setIndexOfCurrentDestination(long l) throws ArrayIndexOutOfBoundsException {
        if (this.routelist == null || l < 0L || l >= (long)this.routelist.length) {
            throw new ArrayIndexOutOfBoundsException((int)l);
        }
        this.indexOfCurrentDestination = l;
    }
}

