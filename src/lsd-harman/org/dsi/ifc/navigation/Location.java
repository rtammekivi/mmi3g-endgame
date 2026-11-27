/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;
import org.dsi.ifc.navigation.LocationDescriptor;

public class Location {
    public int versionOfLocationStructure;
    public boolean versionOfLocationStructureValid;
    public LocationDescriptor[] location;
    public LocationDescriptor[] detail;
    public LocationDescriptor[] guidable;
    public static final int LATEST_VERSION_OF_LOCATION_STRUCTURE = 10;

    public Location() {
        this.versionOfLocationStructure = 0;
        this.versionOfLocationStructureValid = false;
        this.location = null;
        this.detail = null;
        this.guidable = null;
    }

    public Location(int n, boolean bl, LocationDescriptor[] locationDescriptorArray, LocationDescriptor[] locationDescriptorArray2, LocationDescriptor[] locationDescriptorArray3) {
        this.versionOfLocationStructure = n;
        this.versionOfLocationStructureValid = bl;
        this.location = locationDescriptorArray;
        this.detail = locationDescriptorArray2;
        this.guidable = locationDescriptorArray3;
    }

    public int getVersionOfLocationStructure() {
        return this.versionOfLocationStructure;
    }

    public boolean isVersionOfLocationStructureValid() {
        return this.versionOfLocationStructureValid;
    }

    public LocationDescriptor[] getLocation() {
        return this.location;
    }

    public LocationDescriptor[] getDetail() {
        return this.detail;
    }

    public LocationDescriptor[] getGuidable() {
        return this.guidable;
    }

    public String toString() {
        final StringWriter stringWriter = new StringWriter();
        stringWriter.write("Location(");
        stringWriter.write(String.valueOf(this.versionOfLocationStructure));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.versionOfLocationStructureValid));
        stringWriter.write(",");
        if (null == this.location) {
            stringWriter.write("<null>");
        }
        else {
            for (int i = 0; i < this.location.length; ++i) {
                stringWriter.write(this.location[i].toString());
            }
        }
        stringWriter.write(",");
        if (null == this.detail) {
            stringWriter.write("<null>");
        }
        else {
            for (int j = 0; j < this.detail.length; ++j) {
                stringWriter.write(this.detail[j].toString());
            }
        }
        stringWriter.write(",");
        if (null == this.guidable) {
            stringWriter.write("<null>");
        }
        else {
            for (int k = 0; k < this.guidable.length; ++k) {
                stringWriter.write(this.guidable[k].toString());
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }

    public Location(int n, int n2) {
        this.versionOfLocationStructure = 10;
        this.versionOfLocationStructureValid = true;
        this.location = new LocationDescriptor[1];
        this.location[0] = new LocationDescriptor();
        this.location[0].selectionCriterion = 124;
        this.location[0].dataType = 18;
        this.location[0].longitude = n;
        this.location[0].latitude = n2;
    }

    public static final Location createAndReturnCountryLocation(String string) {
        Location location = new Location();
        location.versionOfLocationStructure = 10;
        location.versionOfLocationStructureValid = true;
        location.location = new LocationDescriptor[1];
        location.location[0] = new LocationDescriptor();
        location.location[0].selectionCriterion = 1;
        location.location[0].dataType = 1;
        location.location[0].data = string;
        location.location[0].longitude = 0;
        location.location[0].latitude = 0;
        return location;
    }

    public final int getType() {
        int n;
        if (this.location != null) {
            for (n = 0; n < this.location.length; ++n) {
                if (this.location[n].selectionCriterion == 4096) {
                    return 32768;
                }
            }
        }
        if (this.detail != null) {
            for (n = 0; n < this.detail.length; ++n) {
                if (this.detail[n].selectionCriterion == 4096) {
                    return 32768;
                }
            }
        }
        if (null != this.getDataOfSelectionCriteriaInterval(1281, 1455)) {
            return 32768;
        }
        if (this.location != null) {
            for (n = 0; n < this.location.length; ++n) {
                if (this.location[n].selectionCriterion == 124) {
                    return 124;
                }
            }
        }
        return 0;
    }

    public final int getLongitude() {
        int n;
        if (this.location != null) {
            for (n = 0; n < this.location.length; ++n) {
                if (this.location[n].selectionCriterion == 124) {
                    return this.location[n].longitude;
                }
            }
        }
        if (this.detail != null) {
            for (n = 0; n < this.detail.length; ++n) {
                if (this.detail[n].selectionCriterion == 124) {
                    return this.detail[n].longitude;
                }
            }
        }
        if (this.guidable != null) {
            for (n = 0; n < this.guidable.length; ++n) {
                if (this.guidable[n].selectionCriterion == 124) {
                    return this.guidable[n].longitude;
                }
            }
        }
        return 0;
    }

    public final int getLatitude() {
        int n;
        if (this.location != null) {
            for (n = 0; n < this.location.length; ++n) {
                if (this.location[n].selectionCriterion == 124) {
                    return this.location[n].latitude;
                }
            }
        }
        if (this.detail != null) {
            for (n = 0; n < this.detail.length; ++n) {
                if (this.detail[n].selectionCriterion == 124) {
                    return this.detail[n].latitude;
                }
            }
        }
        if (this.guidable != null) {
            for (n = 0; n < this.guidable.length; ++n) {
                if (this.guidable[n].selectionCriterion == 124) {
                    return this.guidable[n].latitude;
                }
            }
        }
        return 0;
    }

    public final String getCountry() {
        return this.getDataOfSelectionCriteria(1);
    }

    public final String getCountryAbbreviation() {
        return this.getDataOfSelectionCriteria(263);
    }

    public final String getTown() {
        return this.getDataOfSelectionCriteria(2);
    }

    public final String getTownRefinement() {
        return this.getRefinementDataOfSelectionCriteria(2);
    }

    public final String getTowncenter() {
        return this.getDataOfSelectionCriteria(16);
    }

    public final String getZipCode() {
        return this.getDataOfSelectionCriteria(6);
    }

    public final String getStreet() {
        return this.getDataOfSelectionCriteria(3);
    }

    public final String getStreetRefinement() {
        return this.getRefinementDataOfSelectionCriteria(3);
    }

    public final String getJunction() {
        return this.getDataOfSelectionCriteria(4);
    }

    public final String getHousenumber() {
        return this.getDataOfSelectionCriteria(5);
    }

    public final String getPhonenumber() {
        return this.getDataOfSelectionCriteria(8);
    }

    public final String getPoiClass() {
        return this.getPoiValueForPoiType(20);
    }

    public final String getPoiCategory() {
        return this.getPoiValueForPoiType(2);
    }

    public final int getPoiCategoryNumber() {
        return this.getCriteriaNumberForPoiType(2);
    }

    public final String getPoiName() {
        String string = this.getPoiValueForPoiType(1);
        if (string != null) {
            return string;
        }
        string = this.getPoiValueForPoiType(18);
        if (string != null) {
            return string;
        }
        string = this.getDataOfSelectionCriteriaInterval(1281, 1455);
        if (string != null) {
            return string;
        }
        return this.getDataOfSelectionCriteria(16641);
    }

    public static final String getNamePart(String string) {
        return string.substring(0, string.indexOf("\t"));
    }

    public static final String getNumberPart(String string) {
        int n = string.indexOf("#");
        return string.substring(n + 1, string.length());
    }

    public final String getMmiInternalData() {
        return this.getDataOfSelectionCriteria(768);
    }

    public final String getNavigationInternalData() {
        return this.getDataOfSelectionCriteria(121);
    }

    public final boolean isNavigable() {
        return this.getNavigationInternalData() != null;
    }

    public final int getAdditionalFlags() {
        return 0;
    }

    public final int getIconIndex() {
        return this.parseInt(this.getDataOfSelectionCriteria(520));
    }

    public final int getSubIconIndex() {
        return this.parseInt(this.getDataOfSelectionCriteria(282));
    }

    public final int getMotorWayExit() {
        return -1;
    }

    public final String getURLAddress() {
        if (this.detail != null) {
            for (int i = 0; i < this.detail.length - 1; ++i) {
                if (!(this.detail[i].selectionCriterion != 4096 || !Location.getNumberPart(this.detail[i].getData()).equals("22") || this.detail[i + 1].selectionCriterion != 4097)) {
                    return this.detail[i + 1].getData();
                }
            }
        }
        return "";
    }

    public final void removeAll() {
        if (null != this.location) {
            this.location = this.shortenFromPos(this.location, 0);
        }
        if (null != this.detail) {
            this.detail = this.shortenFromPos(this.detail, 0);
        }
        if (null != this.guidable) {
            this.guidable = this.shortenFromPos(this.guidable, 0);
        }
    }

    private LocationDescriptor[] shortenFromPos(LocationDescriptor[] locationDescriptorArray, int n) {
        LocationDescriptor[] locationDescriptorArray2 = new LocationDescriptor[n];
        System.arraycopy((Object)locationDescriptorArray, 0, (Object)locationDescriptorArray2, 0, n);
        return locationDescriptorArray2;
    }

    public final void clearSelectionCriteria(int n) {
        if (null != this.location) {
            for (int i = 0; i < this.location.length; ++i) {
                if (this.location[i].selectionCriterion == n) {
                    this.location = this.shortenFromPos(this.location, i);
                    break;
                }
            }
        }
        if (null != this.detail) {
            this.detail = this.shortenFromPos(this.detail, 0);
        }
        if (null != this.guidable) {
            this.guidable = this.shortenFromPos(this.guidable, 0);
        }
    }

    private void checkExistanceOfFirstElements(int n) throws IllegalArgumentException {
        if (this.location == null || this.location.length < n) {
            throw new IllegalArgumentException("The first " + n + " elements are not set!!!");
        }
        for (int i = 0; i < n; ++i) {
            if (!(this.location[i].getData() != null && this.location[i].getData().length() != 0)) {
                throw new IllegalArgumentException("The first " + n + " elements are not set!!!");
            }
        }
    }

    private void addSelCrit(int n, int n2, String string) {
        this.checkExistanceOfFirstElements(n);
        String string2 = this.getMmiInternalData();
        this.clearSelectionCriteria(768);
        this.clearSelectionCriteria(n2);
        if (this.location.length <= n) {
            LocationDescriptor[] locationDescriptorArray = new LocationDescriptor[n + 1];
            System.arraycopy((Object)this.location, 0, (Object)locationDescriptorArray, 0, n);
            this.location = locationDescriptorArray;
        }
        this.location[n] = new LocationDescriptor(n2, 1, string, 0, 0);
        if (string2 != null && string2.length() > 0) {
            this.setMmiInternalData(string2);
        }
    }

    private void addSelCrit(final int n, final String s) {
        int n2 = 0;
        if (this.location != null) {
            for (int n3 = 0; n3 < this.location.length && n2 == 0; ++n3) {
                if (this.location[n3].getData() != null && this.location[n3].selectionCriterion == n) {
                    n2 = 1;
                    this.location[n3] = new LocationDescriptor(n, 1, s, 0, 0);
                }
            }
            if (n2 == 0) {
                final LocationDescriptor[] location = new LocationDescriptor[this.location.length + 1];
                System.arraycopy(this.location, 0, (Object)location, 0, this.location.length);
                this.location = location;
                this.location[this.location.length - 1] = new LocationDescriptor(n, 1, s, 0, 0);
            }
        }
        else {
            this.location = new LocationDescriptor[1];
            this.location[0] = new LocationDescriptor(n, 1, s, 0, 0);
        }
    }

    public void setCountry(String string) throws IllegalArgumentException {
        this.addSelCrit(0, 1, string);
    }

    public void setCountryAbbreviation(String string) throws IllegalArgumentException {
        this.addSelCrit(1, 263, string);
    }

    public void setTown(String string) throws IllegalArgumentException {
        this.addSelCrit(2, 2, string);
    }

    public void setZip(String string) throws IllegalArgumentException {
        this.addSelCrit(2, 6, string);
    }

    public void setStreet(String string) throws IllegalArgumentException {
        this.addSelCrit(3, 3, string);
    }

    public void setHousenumber(String string) throws IllegalArgumentException {
        this.addSelCrit(4, 5, string);
    }

    public void setJunction(String string) throws IllegalArgumentException {
        this.addSelCrit(4, 4, string);
    }

    public void setMmiInternalData(String string) throws IllegalArgumentException {
        this.addSelCrit(768, string);
    }

    private final String getDataOfSelectionCriteria(int n) {
        int n2;
        if (null != this.location) {
            for (n2 = 0; n2 < this.location.length; ++n2) {
                if (this.location[n2].selectionCriterion == n) {
                    return this.location[n2].getData();
                }
            }
        }
        if (null != this.detail) {
            for (n2 = 0; n2 < this.detail.length; ++n2) {
                if (this.detail[n2].selectionCriterion == n) {
                    return this.detail[n2].getData();
                }
            }
        }
        if (null != this.guidable) {
            for (n2 = 0; n2 < this.guidable.length; ++n2) {
                if (this.guidable[n2].selectionCriterion == n) {
                    return this.guidable[n2].getData();
                }
            }
        }
        return null;
    }

    private final String getRefinementDataOfSelectionCriteria(int n) {
        int n2;
        if (null != this.location) {
            for (n2 = 0; n2 < this.location.length - 1; ++n2) {
                if (!(this.location[n2].selectionCriterion != n || this.location[n2 + 1].selectionCriterion != 127)) {
                    return this.location[n2 + 1].getData();
                }
            }
        }
        if (null != this.detail) {
            for (n2 = 0; n2 < this.detail.length; ++n2) {
                if (!(this.detail[n2].selectionCriterion != n || this.detail[n2 + 1].selectionCriterion != 127)) {
                    return this.detail[n2 + 1].getData();
                }
            }
        }
        if (null != this.guidable) {
            for (n2 = 0; n2 < this.guidable.length; ++n2) {
                if (!(this.guidable[n2].selectionCriterion != n || this.guidable[n2 + 1].selectionCriterion != 127)) {
                    return this.guidable[n2 + 1].getData();
                }
            }
        }
        return null;
    }

    private final String getDataOfSelectionCriteriaInterval(int n, int n2) {
        int n3;
        if (null != this.location) {
            for (n3 = 0; n3 < this.location.length; ++n3) {
                if (!(this.location[n3].selectionCriterion < n || this.location[n3].selectionCriterion > n2)) {
                    return this.location[n3].getData();
                }
            }
        }
        if (null != this.detail) {
            for (n3 = 0; n3 < this.detail.length; ++n3) {
                if (!(this.detail[n3].selectionCriterion < n || this.detail[n3].selectionCriterion > n2)) {
                    return this.detail[n3].getData();
                }
            }
        }
        if (null != this.guidable) {
            for (n3 = 0; n3 < this.guidable.length; ++n3) {
                if (!(this.guidable[n3].selectionCriterion < n || this.guidable[n3].selectionCriterion > n2)) {
                    return this.guidable[n3].getData();
                }
            }
        }
        return null;
    }

    private final String getPoiValueForPoiType(int n) {
        int n3;
        int n2;
        if (null != this.location) {
            for (n3 = 0; n3 < this.location.length - 1; ++n3) {
                n2 = this.location[n3].data.indexOf("#");
                if (!(this.location[n3].selectionCriterion != 4096 || n2 < 0 || Integer.parseInt(this.location[n3].data.substring(n2 + 1)) != n || this.location[n3 + 1].selectionCriterion != 4097)) {
                    return this.location[n3 + 1].getData();
                }
            }
        }
        if (null != this.detail) {
            for (n3 = 0; n3 < this.detail.length - 1; ++n3) {
                n2 = this.detail[n3].data.indexOf("#");
                if (!(this.detail[n3].selectionCriterion != 4096 || n2 < 0 || Integer.parseInt(this.detail[n3].data.substring(n2 + 1)) != n || this.detail[n3 + 1].selectionCriterion != 4097)) {
                    return this.detail[n3 + 1].getData();
                }
            }
        }
        return null;
    }

    private final int getCriteriaNumberForPoiType(int n) {
        int n3;
        int n2;
        if (null != this.location) {
            for (n3 = 0; n3 < this.location.length - 1; ++n3) {
                n2 = this.location[n3].data.indexOf("#");
                if (!(this.location[n3].selectionCriterion != 4096 || n2 < 0 || Integer.parseInt(this.location[n3].data.substring(n2 + 1)) != n || this.location[n3 + 1].selectionCriterion != 4097)) {
                    return this.location[n3 + 1].getSelectionCriterion();
                }
            }
        }
        if (null != this.detail) {
            for (n3 = 0; n3 < this.detail.length - 1; ++n3) {
                n2 = this.detail[n3].data.indexOf("#");
                if (!(this.detail[n3].selectionCriterion != 4096 || n2 < 0 || Integer.parseInt(this.detail[n3].data.substring(n2 + 1)) != n || this.detail[n3 + 1].selectionCriterion != 4097)) {
                    return this.detail[n3 + 1].getSelectionCriterion();
                }
            }
        }
        return 0;
    }

    public Object clone() {
        final Location location = new Location();
        if (this.location != null) {
            location.location = new LocationDescriptor[this.location.length];
            for (int i = 0; i < this.location.length; ++i) {
                location.location[i] = (LocationDescriptor)(this.location[i].clone());
            }
        }
        if (this.detail != null) {
            location.detail = new LocationDescriptor[this.detail.length];
            for (int j = 0; j < this.detail.length; ++j) {
                location.detail[j] = (LocationDescriptor)(this.detail[j].clone());
            }
        }
        if (this.guidable != null) {
            location.guidable = new LocationDescriptor[this.guidable.length];
            for (int k = 0; k < this.guidable.length; ++k) {
                location.guidable[k] = (LocationDescriptor)(this.guidable[k].clone());
            }
        }
        return location;
    }

    public final int getIndexOfSelectionCriterionInLocation(int n) {
        if (null != this.location) {
            for (int i = 0; i < this.location.length; ++i) {
                if (this.location[i].selectionCriterion == n) {
                    return i;
                }
            }
        }
        return -1;
    }

    private int parseInt(String string) {
        try {
            return Integer.parseInt(string);
        }
        catch (NumberFormatException numberFormatException) {
            return 0;
        }
    }
}

