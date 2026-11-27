/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.LocationDescriptor;

public final class LastCity {
    private static final String HAS_STREETS_TRUE = "Y";
    private static final String HAS_STREETS_FALSE = "N";
    private static final String LOCATION_PERSISTENCE_SEPARATOR = "@@@";
    private static final int SEPARATOR_LENGTH = "@@@".length();
    private Location location;
    private boolean streets = false;

    public LastCity(Location location, boolean bl) throws IllegalArgumentException {
        if (location == null || location.getCountry() == null || location.getTown() == null) {
            throw new IllegalArgumentException("Failed to add location: " + LocationFormatter.formatLocationShort(location));
        }
        String string = location.getCountry();
        String string2 = location.getCountryAbbreviation();
        String string3 = location.getTown();
        String string4 = location.getTownRefinement();
        this.init(string, string2, string3, string4, bl);
    }

    public LastCity(String string) throws IllegalArgumentException {
        int n = string.indexOf(LOCATION_PERSISTENCE_SEPARATOR);
        int n2 = string.indexOf(LOCATION_PERSISTENCE_SEPARATOR, n + 3);
        int n3 = string.indexOf(LOCATION_PERSISTENCE_SEPARATOR, n2 + 3);
        int n4 = string.indexOf(LOCATION_PERSISTENCE_SEPARATOR, n3 + 3);
        if (n < 0 || n2 < 0 || n3 < 0 || n4 < 0) {
            throw new IllegalArgumentException("Failed to initialize: " + string);
        }
        String string2 = string.substring(0, n);
        String string3 = string.substring(n + SEPARATOR_LENGTH, n2);
        String string4 = string.substring(n2 + SEPARATOR_LENGTH, n3);
        String string5 = string.substring(n3 + SEPARATOR_LENGTH, n4);
        String string6 = string.substring(n4 + SEPARATOR_LENGTH);
        this.init(string2, string3, string4, string5, HAS_STREETS_TRUE.equals(string6));
    }

    private void init(final String s, final String s2, final String s3, final String s4, final boolean streets) {
        LocationDescriptor[] array = null;
        if (Util.isEmpty(s4)) {
            array = new LocationDescriptor[] { new LocationDescriptor(1, 1, s, 0, 0), new LocationDescriptor(263, 1, s2, 0, 0), new LocationDescriptor(2, 1, s3, 0, 0) };
        }
        else {
            array = new LocationDescriptor[] { new LocationDescriptor(1, 1, s, 0, 0), new LocationDescriptor(263, 1, s2, 0, 0), new LocationDescriptor(2, 1, s3, 0, 0), new LocationDescriptor(127, 1, s4, 0, 0) };
        }
        this.location = new Location(0, false, array, new LocationDescriptor[0], new LocationDescriptor[0]);
        this.streets = streets;
    }

    public Location getLocation() {
        return this.location;
    }

    public boolean hasStreets() {
        return this.streets;
    }

    public String toStorage() {
        String string = this.location.getCountry();
        String string2 = this.location.getCountryAbbreviation();
        String string3 = this.location.getTown();
        String string4 = this.location.getTownRefinement();
        String string5 = this.streets ? HAS_STREETS_TRUE : HAS_STREETS_FALSE;
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append(string);
        stringBuffer.append(LOCATION_PERSISTENCE_SEPARATOR);
        stringBuffer.append(string2);
        stringBuffer.append(LOCATION_PERSISTENCE_SEPARATOR);
        stringBuffer.append(string3);
        stringBuffer.append(LOCATION_PERSISTENCE_SEPARATOR);
        if (!Util.isEmpty(string4)) {
            stringBuffer.append(this.location.getTownRefinement());
        }
        stringBuffer.append(LOCATION_PERSISTENCE_SEPARATOR);
        stringBuffer.append(string5);
        return stringBuffer.toString();
    }

    public boolean matches(String string, String string2) {
        return this.location.getCountryAbbreviation().equals(string2) && this.location.getTown().startsWith(string);
    }

    public boolean equals(final Object o) {
        boolean b = false;
        if (o instanceof LastCity) {
            final String countryAbbreviation = this.location.getCountryAbbreviation();
            final String town = this.location.getTown();
            final String townRefinement = this.location.getTownRefinement();
            final LastCity lastCity = (LastCity)o;
            final String countryAbbreviation2 = lastCity.getLocation().getCountryAbbreviation();
            final String town2 = lastCity.getLocation().getTown();
            final String townRefinement2 = lastCity.getLocation().getTownRefinement();
            if (countryAbbreviation != null && town != null) {
                b = (countryAbbreviation.equals(countryAbbreviation2) && town.equals(town2));
                if (b && townRefinement != null) {
                    b &= townRefinement.equals(townRefinement2);
                }
            }
        }
        return b;
    }

    public String toString() {
        return LocationFormatter.formatLocationShort(this.location);
    }
}

