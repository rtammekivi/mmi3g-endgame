/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class LIValuelistelement {
    public String data;
    public boolean validDestination;
    public boolean toRefine;
    public int realDistance;
    public int criteriaNumber;
    public int iconIndex;
    public int subIconIndex;
    public int longitude;
    public int latitude;
    public String countryAbbreviation;
    public boolean hasGeoIndex;
    public int geoIndex;
    public int additionalFlags;
    public String town;
    public String street;

    public LIValuelistelement() {
        this.data = null;
        this.validDestination = false;
        this.toRefine = false;
        this.realDistance = 0;
        this.criteriaNumber = 0;
        this.iconIndex = 0;
        this.subIconIndex = 0;
        this.longitude = 0;
        this.latitude = 0;
        this.countryAbbreviation = null;
        this.hasGeoIndex = false;
        this.geoIndex = 0;
        this.additionalFlags = 0;
        this.town = null;
        this.street = null;
    }

    public LIValuelistelement(String string, boolean bl, boolean bl2, int n, int n2, int n3, int n4, int n5, int n6, String string2, boolean bl3, int n7, int n8, String string3, String string4) {
        this.data = string;
        this.validDestination = bl;
        this.toRefine = bl2;
        this.realDistance = n;
        this.criteriaNumber = n2;
        this.iconIndex = n3;
        this.subIconIndex = n4;
        this.longitude = n5;
        this.latitude = n6;
        this.countryAbbreviation = string2;
        this.hasGeoIndex = bl3;
        this.geoIndex = n7;
        this.additionalFlags = n8;
        this.town = string3;
        this.street = string4;
    }

    public String getData() {
        return this.data;
    }

    public boolean isValidDestination() {
        return this.validDestination;
    }

    public boolean isToRefine() {
        return this.toRefine;
    }

    public int getRealDistance() {
        return this.realDistance;
    }

    public int getCriteriaNumber() {
        return this.criteriaNumber;
    }

    public int getIconIndex() {
        return this.iconIndex;
    }

    public int getSubIconIndex() {
        return this.subIconIndex;
    }

    public int getLongitude() {
        return this.longitude;
    }

    public int getLatitude() {
        return this.latitude;
    }

    public String getCountryAbbreviation() {
        return this.countryAbbreviation;
    }

    public boolean isHasGeoIndex() {
        return this.hasGeoIndex;
    }

    public int getGeoIndex() {
        return this.geoIndex;
    }

    public int getAdditionalFlags() {
        return this.additionalFlags;
    }

    public String getTown() {
        return this.town;
    }

    public String getStreet() {
        return this.street;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("LIValuelistelement(");
        stringWriter.write(this.data);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.validDestination));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.toRefine));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.realDistance));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.criteriaNumber));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.iconIndex));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.subIconIndex));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.longitude));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.latitude));
        stringWriter.write(",");
        stringWriter.write(this.countryAbbreviation);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.hasGeoIndex));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.geoIndex));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.additionalFlags));
        stringWriter.write(",");
        stringWriter.write(this.town);
        stringWriter.write(",");
        stringWriter.write(this.street);
        stringWriter.write(")");
        return stringWriter.toString();
    }

    public final String getDataForSetInput() {
        if (this.hasGeoIndex) {
            return this.data + "\t@" + this.geoIndex;
        }
        return this.data;
    }
}

