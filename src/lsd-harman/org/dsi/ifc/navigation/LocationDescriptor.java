/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class LocationDescriptor {
    public int selectionCriterion;
    public int dataType;
    public String data;
    public int longitude;
    public int latitude;

    public LocationDescriptor() {
        this.selectionCriterion = 0;
        this.dataType = 0;
        this.data = null;
        this.longitude = 0;
        this.latitude = 0;
    }

    public LocationDescriptor(int n, int n2, String string, int n3, int n4) {
        this.selectionCriterion = n;
        this.dataType = n2;
        this.data = string;
        this.longitude = n3;
        this.latitude = n4;
    }

    public int getSelectionCriterion() {
        return this.selectionCriterion;
    }

    public int getDataType() {
        return this.dataType;
    }

    public String getData() {
        return this.data;
    }

    public int getLongitude() {
        return this.longitude;
    }

    public int getLatitude() {
        return this.latitude;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("LocationDescriptor(");
        stringWriter.write(String.valueOf(this.selectionCriterion));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.dataType));
        stringWriter.write(",");
        stringWriter.write(this.data);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.longitude));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.latitude));
        stringWriter.write(")");
        return stringWriter.toString();
    }

    public Object clone() {
        return new LocationDescriptor(this.selectionCriterion, this.dataType, this.data, this.longitude, this.latitude);
    }
}

