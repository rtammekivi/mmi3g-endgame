// 
// Decompiled by Procyon v0.6.0
// 

package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class TryBestMatchResultData
{
    public Location location;
    public short[] locationDescriptorStates;
    
    public TryBestMatchResultData() {
        this.location = null;
        this.locationDescriptorStates = null;
    }
    
    public TryBestMatchResultData(final Location location, final short[] locationDescriptorStates) {
        this.location = location;
        this.locationDescriptorStates = locationDescriptorStates;
    }
    
    public Location getLocation() {
        return this.location;
    }
    
    public short[] getLocationDescriptorStates() {
        return this.locationDescriptorStates;
    }
    
    public String toString() {
        final StringWriter stringWriter = new StringWriter();
        stringWriter.write("TryBestMatchResultData(");
        stringWriter.write((null != this.location) ? this.location.toString() : "<null>");
        stringWriter.write(",");
        if (null == this.locationDescriptorStates) {
            stringWriter.write("<null>");
        }
        else {
            for (int i = 0; i < this.locationDescriptorStates.length; ++i) {
                stringWriter.write(String.valueOf(this.locationDescriptorStates[i]));
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
    
    private short getTBMStOfSelectionCriteria(final int n) {
        final int indexOfSelectionCriterionInLocation = this.location.getIndexOfSelectionCriterionInLocation(n);
        if (0 <= indexOfSelectionCriterionInLocation && indexOfSelectionCriterionInLocation < this.locationDescriptorStates.length && this.locationDescriptorStates.length == this.location.location.length) {
            return this.locationDescriptorStates[indexOfSelectionCriterionInLocation];
        }
        return -1;
    }
    
    private short getTBMStOfSelectionCriteriaRefinement(final int n) {
        final int n2 = this.location.getIndexOfSelectionCriterionInLocation(n) + 1;
        if (0 <= n2 && n2 < this.locationDescriptorStates.length && this.locationDescriptorStates.length == this.location.location.length && this.location.location[n2].selectionCriterion == 127) {
            return this.locationDescriptorStates[n2];
        }
        return -1;
    }
    
    public Location getLocationWithValidData() {
        int length = this.location.location.length;
        for (int n = 0; n < this.location.location.length && length == this.location.location.length; ++n) {
            if (this.locationDescriptorStates[n] != 0) {
                length = n;
            }
        }
        final LocationDescriptor[] location = new LocationDescriptor[length];
        System.arraycopy(this.location.location, 0, (Object)location, 0, length);
        final Location location2 = new Location();
        location2.location = location;
        return location2;
    }
    
    public short getTBMStCountry() {
        return this.getTBMStOfSelectionCriteria(1);
    }
    
    public short getTBMStTown() {
        return this.getTBMStOfSelectionCriteria(2);
    }
    
    public short getTBMStTownRefinement() {
        return this.getTBMStOfSelectionCriteriaRefinement(2);
    }
    
    public short getTBMStZipCode() {
        return this.getTBMStOfSelectionCriteria(6);
    }
    
    public short getTBMStStreet() {
        return this.getTBMStOfSelectionCriteria(3);
    }
    
    public short getTBMStStreetRefinement() {
        return this.getTBMStOfSelectionCriteriaRefinement(3);
    }
    
    public short getTBMStHousenumber() {
        return this.getTBMStOfSelectionCriteria(5);
    }
}
