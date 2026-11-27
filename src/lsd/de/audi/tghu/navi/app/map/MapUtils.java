/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.TopDest;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBNavigationData;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.navigation.Location;

class MapUtils {
    private static final float ADD_COUNTRY_ZOOM = 5000000.0f;
    private static LogChannel sLogChannel = Framework.getLogChannel("App.Map.Main");

    MapUtils() {
    }

    static String ExtractLocation(CPPosInfo cPPosInfo) {
        Location location;
        location = cPPosInfo.getTLocation();
        if (location == null) {
            sLogChannel.log(10000, 263297);
            return null;
        }
        Context context = Map.GetInstance().getActiveContext();
        StringBuffer stringBuffer = new StringBuffer();
        String string;
        if (context.getZoomList()[context.getZoomListIndex()] > 5000000.0f) {
            string = LocationFormatter.formatCountry(location);
            MapUtils.addLine(stringBuffer, string);
        }
        string = LocationFormatter.formatCity(location);
        String string2 = LocationFormatter.formatStreet(location);
        if (Util.isHURegion(1)) {
            MapUtils.addLine(stringBuffer, string2);
            MapUtils.addLine(stringBuffer, string);
        } else {
            MapUtils.addLine(stringBuffer, string);
            MapUtils.addLine(stringBuffer, string2);
        }
        if (stringBuffer.length() > 0) {
            return stringBuffer.toString();
        }
        sLogChannel.log(10000000, "MapUtils#ExtractLocation() - failed to format location: %1!", (Object)LocationFormatter.formatLocationShort(location));
        return null;
    }

    private static void addLine(StringBuffer stringBuffer, String string) {
        if (stringBuffer != null && !Util.isEmpty(string)) {
            if (stringBuffer.length() > 0) {
                stringBuffer.append('\n');
            }
            stringBuffer.append(string);
        }
    }

    static String ExtractPOIfromLocation(Location location) {
        String string = LocationFormatter.formatPOIName(location);
        String string2 = LocationFormatter.formatStreetHousenumber(location);
        String string3 = LocationFormatter.formatPhonenumber(location);
        StringBuffer stringBuffer = new StringBuffer();
        if (!Util.isEmpty(string)) {
            stringBuffer.append(string);
        } else {
            String string4 = LocationFormatter.formatPOICategory(location);
            stringBuffer.append(string4);
        }
        if (!(Util.isEmpty(string2) || !Util.isEmpty(string) && string.equals(string2))) {
            stringBuffer.append('\n').append(string2);
        }
        if (!Util.isEmpty(string3)) {
            stringBuffer.append('\n').append(string3);
        }
        if (stringBuffer.length() > 0) {
            return stringBuffer.toString();
        }
        sLogChannel.log(10000000, "MapUtils#ExtractPOIfromLocation() - failed to format POI: %1!", (Object)LocationFormatter.formatLocationShort(location));
        return null;
    }

    static String ExtractPOI(CPPosInfo[] cPPosInfoArray, int n) {
        String string = null;
        Location location;
        Location location2;
        int n3 = 0;
        location = cPPosInfoArray[n].getTLocation();
        if (location == null) {
            sLogChannel.log(10000, 263299);
            return "Error: POI location = null";
        }
        int n4 = location.getPoiCategoryNumber();
        for (int i = n; i < cPPosInfoArray.length; ++i) {
            if (cPPosInfoArray[i].getEInfoType() != 1 && cPPosInfoArray[i].getEInfoType() != 3 || (location2 = cPPosInfoArray[i].getTLocation()) == null) continue;
            if (location2.getPoiCategoryNumber() == n4) {
                ++n3;
            }
        }
        if (n3 > 1) {
            int n2;
            string = n3 + " " + location.getPoiCategory();
            if ((n2 = string.indexOf(9, 2)) >= 0) {
                string = string.substring(0, n2);
            }
        } else {
            string = MapUtils.ExtractPOIfromLocation(location);
        }
        return string;
    }

    static String ExtractPOI3D(CPPosInfo[] cPPosInfoArray, int n) {
        return MapUtils.ExtractPOIfromLocation(cPPosInfoArray[n].getTLocation());
    }

    static String ExtractTOP(CPPosInfo cPPosInfo, TopDest[] topDestArray) {
        long l = cPPosInfo.getObjectId();
        for (int i = 0; i < topDestArray.length; ++i) {
            if (l == topDestArray[i].mMapFlag.handle) {
                StringBuffer stringBuffer = new StringBuffer();
                int n = topDestArray[i].mADBIndex;
                ADBEntry aDBEntry = Map.GetInstance().getActiveContext().getADBEntry(n);
                stringBuffer.append(aDBEntry.getGeneralDescription());
                if (aDBEntry.getAddressData() != null) {
                    for (int j = 0; j < 2; ++j) {
                        ADBNavigationData aDBNavigationData = aDBEntry.getNavigationData()[j];
                        String string = aDBNavigationData.getNaviLocation().getStreet();
                        if (string != null) {
                            stringBuffer.append('\n').append(string);
                            string = aDBNavigationData.getNaviLocation().getHousenumber();
                            if (string != null) {
                                stringBuffer.append(' ').append(string);
                                break;
                            }
                            string = aDBNavigationData.getNaviLocation().getJunction();
                            if (string != null) {
                                stringBuffer.append('\n').append(string);
                            }
                            break;
                        }
                    }
                }
                return stringBuffer.toString();
            }
        }
        return null;
    }
}

