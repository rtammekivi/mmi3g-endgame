/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.google;

public class GooglePOIValuelistElement {
    public int longitude;
    public int latitude;
    public String name;
    public String street;
    public String postal;
    public String city;
    public String region;
    public String country;
    public String phone;
    public String url;
    public String description;

    public GooglePOIValuelistElement() {
        this.longitude = -1;
        this.latitude = -1;
        this.name = "";
        this.street = "";
        this.postal = "";
        this.city = "";
        this.region = "";
        this.country = "";
        this.phone = "";
        this.url = "";
        this.description = "";
    }

    public GooglePOIValuelistElement(int n, int n2, String string, String string2, String string3, String string4, String string5, String string6, String string7, String string8, String string9) {
        this.longitude = n;
        this.latitude = n2;
        this.name = string;
        this.street = string2;
        this.postal = string3;
        this.city = string4;
        this.region = string5;
        this.country = string6;
        this.phone = string7;
        this.url = string8;
        this.description = string9;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("[GooglePOIValuelistElement:");
        stringBuffer.append("longitude=");
        stringBuffer.append(this.longitude);
        stringBuffer.append(", latitude=");
        stringBuffer.append(this.latitude);
        stringBuffer.append(", name=");
        stringBuffer.append(this.name);
        stringBuffer.append(", street=");
        stringBuffer.append(this.street);
        stringBuffer.append(", postal=");
        stringBuffer.append(this.postal);
        stringBuffer.append(", city=");
        stringBuffer.append(this.city);
        stringBuffer.append(", region=");
        stringBuffer.append(this.region);
        stringBuffer.append(", country=");
        stringBuffer.append(this.country);
        stringBuffer.append(", phone=");
        stringBuffer.append(this.phone);
        stringBuffer.append(", url=");
        stringBuffer.append(this.url);
        stringBuffer.append(", description=");
        stringBuffer.append(this.description);
        stringBuffer.append("]");
        return stringBuffer.toString();
    }
}

