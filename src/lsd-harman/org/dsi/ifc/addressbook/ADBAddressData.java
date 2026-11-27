/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.addressbook;

import java.io.StringWriter;

public class ADBAddressData {
    public long addressID;
    public long addressType;
    public String street;
    public String locality;
    public String country;
    public String postOfficeBox;
    public String region;
    public String postalCode;
    public String unstructured;

    public ADBAddressData() {
        this.addressID = 0L;
        this.addressType = 0L;
        this.street = null;
        this.locality = null;
        this.country = null;
        this.postOfficeBox = null;
        this.region = null;
        this.postalCode = null;
        this.unstructured = null;
    }

    public ADBAddressData(long l, long l2, String string, String string2, String string3, String string4, String string5, String string6, String string7) {
        this.addressID = l;
        this.addressType = l2;
        this.street = string;
        this.locality = string2;
        this.country = string3;
        this.postOfficeBox = string4;
        this.region = string5;
        this.postalCode = string6;
        this.unstructured = string7;
    }

    public long getAddressID() {
        return this.addressID;
    }

    public long getAddressType() {
        return this.addressType;
    }

    public String getStreet() {
        return this.street;
    }

    public String getLocality() {
        return this.locality;
    }

    public String getCountry() {
        return this.country;
    }

    public String getPostOfficeBox() {
        return this.postOfficeBox;
    }

    public String getRegion() {
        return this.region;
    }

    public String getPostalCode() {
        return this.postalCode;
    }

    public String getUnstructured() {
        return this.unstructured;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ADBAddressData(");
        stringWriter.write(String.valueOf(this.addressID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.addressType));
        stringWriter.write(",");
        stringWriter.write(this.street);
        stringWriter.write(",");
        stringWriter.write(this.locality);
        stringWriter.write(",");
        stringWriter.write(this.country);
        stringWriter.write(",");
        stringWriter.write(this.postOfficeBox);
        stringWriter.write(",");
        stringWriter.write(this.region);
        stringWriter.write(",");
        stringWriter.write(this.postalCode);
        stringWriter.write(",");
        stringWriter.write(this.unstructured);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

