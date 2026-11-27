/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.addressbook;

import java.io.StringWriter;
import org.dsi.ifc.navigation.Location;

public class ADBNavigationData {
    public long naviID;
    public long naviType;
    public boolean topDestination;
    public Location naviLocation;
    public long version;
    public String geoPosition;
    public String street;
    public String locality;

    public ADBNavigationData() {
        this.naviID = 0L;
        this.naviType = 0L;
        this.topDestination = false;
        this.naviLocation = null;
        this.version = 0L;
        this.geoPosition = null;
        this.street = null;
        this.locality = null;
    }

    public ADBNavigationData(long l, long l2, boolean bl, Location location, long l3, String string, String string2, String string3) {
        this.naviID = l;
        this.naviType = l2;
        this.topDestination = bl;
        this.naviLocation = location;
        this.version = l3;
        this.geoPosition = string;
        this.street = string2;
        this.locality = string3;
    }

    public long getNaviID() {
        return this.naviID;
    }

    public long getNaviType() {
        return this.naviType;
    }

    public boolean isTopDestination() {
        return this.topDestination;
    }

    public Location getNaviLocation() {
        return this.naviLocation;
    }

    public long getVersion() {
        return this.version;
    }

    public String getGeoPosition() {
        return this.geoPosition;
    }

    public String getStreet() {
        return this.street;
    }

    public String getLocality() {
        return this.locality;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ADBNavigationData(");
        stringWriter.write(String.valueOf(this.naviID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.naviType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.topDestination));
        stringWriter.write(",");
        stringWriter.write(null != this.naviLocation ? this.naviLocation.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.version));
        stringWriter.write(",");
        stringWriter.write(this.geoPosition);
        stringWriter.write(",");
        stringWriter.write(this.street);
        stringWriter.write(",");
        stringWriter.write(this.locality);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

