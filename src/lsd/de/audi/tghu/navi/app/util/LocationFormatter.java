/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.atip.metrics.GeoMetric;
import de.audi.tghu.navi.app.poi.PhoneUtil;
import de.audi.tghu.navi.app.util.MMIInternalData;
import de.audi.tghu.navi.app.util.TextUtil;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.LocationDescriptor;

public class LocationFormatter {
    private static GeoMetric geoMetric = new GeoMetric();

    public static String formatCountryAbbreviation(Location location) {
        String string = "";
        if (location != null && !Util.isEmpty(location.getCountryAbbreviation())) {
            string = location.getCountryAbbreviation();
            string = Util.unrollRotatingEntry(string);
        }
        return string;
    }

    public static String formatCountry(Location location) {
        String string = "";
        if (location != null && !Util.isEmpty(location.getCountry())) {
            string = Util.unrollRotatingEntry(location.getCountry());
        }
        return string;
    }

    public static String formatGeocoordinates(Location location) {
        LocationDescriptor locationDescriptor = Util.getGeoCoordsFromLocation(location);
        if (locationDescriptor == null) {
            return "";
        }
        geoMetric.setGeoValues(locationDescriptor.getLatitude(), locationDescriptor.getLongitude());
        return geoMetric.format();
    }

    public static String formatLatitude(Location location) {
        LocationDescriptor locationDescriptor = Util.getGeoCoordsFromLocation(location);
        if (locationDescriptor == null) {
            return "";
        }
        geoMetric.setGeoValues(locationDescriptor.getLatitude(), locationDescriptor.getLongitude());
        return geoMetric.formatLatitude();
    }

    public static String formatLongitude(Location location) {
        LocationDescriptor locationDescriptor = Util.getGeoCoordsFromLocation(location);
        if (locationDescriptor == null) {
            return "";
        }
        geoMetric.setGeoValues(locationDescriptor.getLatitude(), locationDescriptor.getLongitude());
        return geoMetric.formatLongitude();
    }

    public static String formatCity(Location location) {
        String string = "";
        if (location != null && !Util.isEmpty(location.getTown())) {
            string = Util.unrollRotatingEntry(location.getTown());
        }
        return string;
    }

    public static String formatCityZipTextfield(Location location) {
        String string = LocationFormatter.formatCityTitle(location);
        String string2 = location.getZipCode();
        if (!Util.isEmpty(string2)) {
            string2 = Util.unrollRotatingEntry(string2);
        }
        boolean bl = !Util.isEmpty(string);
        boolean bl2 = !Util.isEmpty(string2);
        StringBuffer stringBuffer = new StringBuffer();
        if (bl && bl2) {
            if (Util.isHURegion(1)) {
                stringBuffer.append(string).append(' ').append(string2);
            } else {
                stringBuffer.append(string2).append(' ').append(string);
            }
        } else if (bl) {
            stringBuffer.append(string);
        } else if (bl2) {
            stringBuffer.append(string2);
        }
        return stringBuffer.toString();
    }

    public static String formatCityTitle(Location location) {
        StringBuffer stringBuffer = new StringBuffer();
        String string = location.getTown();
        String string2 = location.getTownRefinement();
        if (!Util.isEmpty(string)) {
            stringBuffer.append(Util.unrollRotatingEntry(string));
            if (!Util.isEmpty(string2)) {
                stringBuffer.append(", ").append(Util.unrollRotatingEntry(string2));
            }
        }
        return stringBuffer.toString();
    }

    public static String formatStreetTextfield(final Location location) {
        String s;
        if (!Util.isEmpty(location.getTowncenter())) {
            s = Util.unrollRotatingEntry(TextUtil.getCenterName());
        }
        else if (!Util.isEmpty(location.getStreet())) {
            s = Util.unrollRotatingEntry(location.getStreet());
        }
        else if ((!Util.isEmpty(location.getTown()) || !Util.isEmpty(location.getZipCode())) && Util.getGeoCoordsFromLocation(location) == null && location.getType() != 32768) {
            s = Util.unrollRotatingEntry(TextUtil.getCenterName());
        }
        else {
            s = "";
        }
        return s;
    }

    public static String formatStreet(Location location) {
        String string = "";
        if (location != null && !Util.isEmpty(location.getStreet())) {
            string = Util.unrollRotatingEntry(location.getStreet());
        }
        return string;
    }

    public static String formatStreetHousenumber(Location location) {
        String string = LocationFormatter.formatStreet(location);
        if (!Util.isEmpty(string)) {
            String string2 = location.getHousenumber();
            if (!Util.isEmpty(string2)) {
                StringBuffer stringBuffer = new StringBuffer();
                if (Util.isHURegion(1)) {
                    stringBuffer.append(string2).append(' ').append(string);
                } else {
                    stringBuffer.append(string).append(' ').append(string2);
                }
                string = stringBuffer.toString();
            }
        } else {
            string = "";
        }
        return string;
    }

    public static String formatHousenumber(Location location) {
        String string = !Util.isEmpty(location.getHousenumber()) ? location.getHousenumber() : "";
        string = Util.unrollRotatingEntry(string);
        return string;
    }

    public static String formatTownCenter(Location location) {
        String string = !Util.isEmpty(location.getTowncenter()) ? Util.unrollRotatingEntry(location.getTowncenter()) : "";
        return string;
    }

    public static String formatJunction(Location location) {
        String string = !Util.isEmpty(location.getJunction()) ? Util.unrollRotatingEntry(location.getJunction()) : "";
        return string;
    }

    public static String formatPOIName(Location location) {
        return Util.stripNumber(Util.unrollRotatingEntry(location.getPoiName()));
    }

    public static String formatPOICategory(final Location location) {
        String namePart;
        final String poiCategory = location.getPoiCategory();
        if (!Util.isEmpty(poiCategory)) {
            namePart = Location.getNamePart(poiCategory);
        }
        else {
            namePart = "";
        }
        return namePart;
    }

    public static int getIconRessourceID(final Location location) {
        int resolvePOIIconRessourceID;
        final int iconIndex = location.getIconIndex();
        final int subIconIndex = location.getSubIconIndex();
        if (iconIndex != 0) {
            resolvePOIIconRessourceID = Util.resolvePOIIconRessourceID(iconIndex, subIconIndex);
        }
        else {
            resolvePOIIconRessourceID = -1;
        }
        return resolvePOIIconRessourceID;
    }

    public static String formatPhonenumber(final Location location) {
        String phonenumber = location.getPhonenumber();
        if (!Util.isEmpty(phonenumber)) {
            phonenumber = PhoneUtil.formatPhonenumber(phonenumber);
        }
        else {
            phonenumber = "";
        }
        return phonenumber;
    }

    public static String formatAddressbookTitle(Location location) {
        String string = "";
        String string2 = location.getMmiInternalData();
        if (!Util.isEmpty(string2)) {
            MMIInternalData mMIInternalData = new MMIInternalData(string2);
            string = mMIInternalData.getValue("Title");
        }
        return string;
    }

    public static String formatLocation(Location location, String string) {
        StringBuffer stringBuffer = new StringBuffer();
        if (location != null) {
            String string2 = LocationFormatter.formatCountry(location);
            String string3 = LocationFormatter.formatCountryAbbreviation(location);
            String string4 = LocationFormatter.formatCityZipTextfield(location);
            String string5 = LocationFormatter.formatStreet(location);
            String string6 = LocationFormatter.formatHousenumber(location);
            String string7 = LocationFormatter.formatTownCenter(location);
            String string8 = LocationFormatter.formatJunction(location);
            String string9 = LocationFormatter.formatGeocoordinates(location);
            String string10 = LocationFormatter.formatPOIName(location);
            String string11 = LocationFormatter.formatAddressbookTitle(location);
            boolean bl = Util.isPetrolStation(location);
            String string12 = location.getNavigationInternalData();
            if (!Util.isEmpty(string2)) {
                stringBuffer.append(string).append("Country: ").append(string2).append("\n");
            }
            if (!Util.isEmpty(string3)) {
                stringBuffer.append(string).append("CountryAbbreviation: ").append(string3).append("\n");
            }
            if (!Util.isEmpty(string4)) {
                stringBuffer.append(string).append("CityZip: ").append(string4).append("\n");
            }
            if (!Util.isEmpty(string5)) {
                stringBuffer.append(string).append("Street: ").append(string5).append("\n");
            }
            if (!Util.isEmpty(string6)) {
                stringBuffer.append(string).append("HouseNumber: ").append(string6).append("\n");
            }
            if (!Util.isEmpty(string7)) {
                stringBuffer.append(string).append("Towncenter: ").append(string7).append("\n");
            }
            if (!Util.isEmpty(string8)) {
                stringBuffer.append(string).append("Junction: ").append(string8).append("\n");
            }
            if (!Util.isEmpty(string9)) {
                stringBuffer.append(string).append("GeoCoordinates: ").append(string9).append("\n");
            }
            if (!Util.isEmpty(string10)) {
                stringBuffer.append(string).append("POIName: ").append(string10).append("\n");
            }
            if (!Util.isEmpty(string11)) {
                stringBuffer.append(string).append("Title: ").append(string11).append("\n");
            }
            if (bl) {
                stringBuffer.append(string).append("PETROL\n");
            }
            if (!Util.isEmpty(string12)) {
                stringBuffer.append(string).append("NavID: available");
                int n = string12.length();
                stringBuffer.append(" [");
                for (int i = 0; i < n; ++i) {
                    stringBuffer.append(Integer.toHexString(string12.charAt(i)));
                }
                stringBuffer.append("]");
                stringBuffer.append("\n");
            }
        } else {
            stringBuffer.append("INVALID ROUTE DESTINATION\n");
        }
        return stringBuffer.toString();
    }

    public static String formatLocationShort(Location location) {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("[");
        if (location != null) {
            String string = LocationFormatter.formatCountry(location);
            String string2 = LocationFormatter.formatCountryAbbreviation(location);
            String string3 = LocationFormatter.formatCityZipTextfield(location);
            String string4 = LocationFormatter.formatStreet(location);
            String string5 = LocationFormatter.formatHousenumber(location);
            String string6 = LocationFormatter.formatTownCenter(location);
            String string7 = LocationFormatter.formatJunction(location);
            String string8 = LocationFormatter.formatGeocoordinates(location);
            String string9 = LocationFormatter.formatPOIName(location);
            String string10 = LocationFormatter.formatAddressbookTitle(location);
            boolean bl = Util.isPetrolStation(location);
            String string11 = location.getNavigationInternalData();
            if (!Util.isEmpty(string)) {
                stringBuffer.append(string).append(", ");
            }
            if (!Util.isEmpty(string2)) {
                stringBuffer.append(string2).append(", ");
            }
            if (!Util.isEmpty(string3)) {
                stringBuffer.append(string3).append(", ");
            }
            if (!Util.isEmpty(string4)) {
                stringBuffer.append(string4).append(", ");
            }
            if (!Util.isEmpty(string5)) {
                stringBuffer.append(string5).append(", ");
            }
            if (!Util.isEmpty(string6)) {
                stringBuffer.append(string6).append(", ");
            }
            if (!Util.isEmpty(string7)) {
                stringBuffer.append(string7).append(", ");
            }
            if (!Util.isEmpty(string8)) {
                stringBuffer.append(string8).append(", ");
            }
            if (!Util.isEmpty(string9)) {
                stringBuffer.append(string9).append(", ");
            }
            if (!Util.isEmpty(string10)) {
                stringBuffer.append(string10).append(", ");
            }
            if (bl) {
                stringBuffer.append("PETROL, ");
            }
            if (!Util.isEmpty(string11)) {
                stringBuffer.append("NavID");
            }
        } else {
            stringBuffer.append("null");
        }
        stringBuffer.append("]");
        return stringBuffer.toString();
    }
}

