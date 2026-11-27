/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.MatchspellerModelApp;
import de.audi.atip.interapp.icon.ExtRenderingInfo;
import de.audi.atip.interapp.icon.RenderingInfo;
import de.audi.atip.interapp.icon.RenderingInfoProvider;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.metrics.Distance;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.MMIInternalData;
import java.util.Date;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.LocationDescriptor;
import org.dsi.ifc.navigation.PosPosition;

public class Util {
    public static final int DIRECTION_STRAIGHT = 0;
    public static final int DIRECTION_STRAIGHT_RIGHT = 1;
    public static final int DIRECTION_RIGHT = 2;
    public static final int DIRECTION_BEHIND_RIGHT = 3;
    public static final int DIRECTION_BEHIND = 4;
    public static final int DIRECTION_BEHIND_LEFT = 5;
    public static final int DIRECTION_LEFT = 6;
    public static final int DIRECTION_STRAIGHT_LEFT = 7;
    public static final float NNE = 337.5f;
    public static final float ENE = 292.5f;
    public static final float ESE = 247.5f;
    public static final float SSE = 202.5f;
    public static final float SSW = 157.5f;
    public static final float WSW = 112.5f;
    public static final float WNW = 67.5f;
    public static final float NNW = 22.5f;
    public static final double EARTHEQUATORRADIUS = 6371000.8;
    public static final int MEDIUM_UNKNWON = -1;
    public static final int MEDIUM_HDD = 0;
    public static final int MEDIUM_SD_1 = 1;
    public static final int MEDIUM_SD_2 = 2;
    public static final int MEDIUM_INTERNAL_DRIVE = 3;
    public static final Location TOR9 = new Location(136106718, 582115815);
    private static final float STEP = 1.40625f;
    private static Distance distance = new Distance(0.0f, 1);
    private static Distance height = new Distance(0.0f, 1);
    private static DateMetric dateMetric = new DateMetric(new Date(), 2);

    public static final String beautifyRotatingListEntry(String string) {
        int n;
        if (string != null && (n = string.indexOf(37)) != -1) {
            StringBuffer stringBuffer = new StringBuffer();
            stringBuffer.append(string.substring(0, n));
            stringBuffer.append(", ");
            stringBuffer.append(string.substring(n + 1));
            string = stringBuffer.toString();
        }
        return string;
    }

    public static final String unrollRotatingEntry(String string) {
        int n;
        if (string != null && (n = string.indexOf(37)) != -1) {
            StringBuffer stringBuffer = new StringBuffer();
            stringBuffer.append(string.substring(n + 1));
            if (stringBuffer.charAt(stringBuffer.length() - 1) != ' ') {
                stringBuffer.append(' ');
            }
            stringBuffer.append(string.substring(0, n));
            string = stringBuffer.toString();
        }
        return string;
    }

    public static boolean isEmpty(String string) {
        return string == null || string.length() == 0;
    }

    public static boolean hasCharacter(String string, int n) {
        int n2 = -1;
        if (!Util.isEmpty(string)) {
            n2 = string.indexOf(n);
        }
        return n2 != -1;
    }

    public static void setModelStatus(HMIModelApp hMIModelApp, int n) {
        int n2 = hMIModelApp.getStatus();
        if (n2 != n) {
            hMIModelApp.setStatus(n);
        }
    }

    public static synchronized String formatDistance(int n, int n2) {
        if (n >= 0) {
            distance.setValue((float)n / 1000.0f);
            return distance.formatByMode(n2);
        }
        Navigation.getLogChannel().log(100000, 263964, (long)n, (long)n2);
        return "";
    }

    public static synchronized String formatDate(long l) {
        if (l >= 0L) {
            dateMetric.setDate(l);
            return dateMetric.format();
        }
        Navigation.getLogChannel().log(100000, 263965, l);
        return "";
    }

    public static synchronized String formatHeight(int n) {
        height.setValue((float)n / 1000.0f);
        return height.formatByMode(2);
    }

    public static final int convertRotatingDirection(int n, int n2) {
        int n3 = 0;
        int n4 = (256 + n - n2) % 256;
        float f = (float)n4 * 1.40625f;
        if (337.5f <= f || f < 22.5f) {
            n3 = 0;
        } else if (22.5f <= f && f < 67.5f) {
            n3 = 7;
        } else if (67.5f <= f && f < 112.5f) {
            n3 = 6;
        } else if (112.5f <= f && f < 157.5f) {
            n3 = 5;
        } else if (157.5f <= f && f < 202.5f) {
            n3 = 4;
        } else if (202.5f <= f && f < 247.5f) {
            n3 = 3;
        } else if (247.5f <= f && f < 292.5f) {
            n3 = 2;
        } else if (292.5f <= f && f < 337.5f) {
            n3 = 1;
        } else {
            Navigation.getLogChannel().log(100000, 263966, (long)n, (long)n2);
        }
        return n3;
    }

    public static void updateChoice(ChoiceModelApp choiceModelApp, boolean bl, boolean bl2) {
        if (!bl) {
            choiceModelApp.setValue(3);
            return;
        }
        if (bl2) {
            choiceModelApp.setValue(1);
            return;
        }
        choiceModelApp.setValue(0);
    }

    public static void updateSpeller(MatchspellerModelApp matchspellerModelApp, String string, String string2, String string3, boolean bl, boolean bl2) {
        if (Util.hasCharacter(string, 37) && !Util.hasCharacter(string, 44)) {
            string = string + ",";
        }
        string3 = string3 != null ? string3 : "";
        int n = bl2 ? 1 : 0;
        matchspellerModelApp.setCompletionText(string3);
        matchspellerModelApp.setFullMatch(bl);
        matchspellerModelApp.setText(Util.beautifyRotatingListEntry(string2));
        matchspellerModelApp.setValidChars(string, n);
        matchspellerModelApp.setStatus(1);
    }

    public static void updateHousenmuberSpeller(String string, String string2, boolean bl, boolean bl2) {
        MatchspellerModelApp matchspellerModelApp = Navigation.getModelBank().housenumberMatchspeller;
        matchspellerModelApp.setMatchCount(1, 0);
        matchspellerModelApp.setText(Util.beautifyRotatingListEntry(string2));
        int n = bl2 ? 1 : 0;
        int n2 = bl ? 1 : 0;
        matchspellerModelApp.setCompletionText("");
        if (string.indexOf(37) > -1 && string.indexOf(44) < 0) {
            matchspellerModelApp.setValidChars(string + ",", n, n2);
        } else {
            matchspellerModelApp.setValidChars(string, n, n2);
        }
        matchspellerModelApp.setStatus(1);
    }

    public static final boolean isBasic() {
        return SysConst.getSysConst(28) == 2;
    }

    public static final boolean isHURegion(int n) {
        return n == SysConst.getSysConst(29);
    }

    public static int parseInteger(String string) {
        try {
            return Integer.parseInt(string);
        }
        catch (NumberFormatException numberFormatException) {
            Navigation.getLogChannel().log(100000, 263967, (Object)string);
            return 0;
        }
    }

    public static int resolvePOIIconRessourceID(String string, int n) {
        int n2 = -1;
        if (string != null) {
            try {
                int n3 = Integer.parseInt(string);
                n2 = Util.resolvePOIIconRessourceID(n3, n);
            }
            catch (NumberFormatException numberFormatException) {
                Navigation.getLogChannel().log(100000, 263968, (Object)string);
            }
        }
        return n2;
    }

    public static int resolvePOIIconRessourceID(int n, int n2) {
        RenderingInfoProvider renderingInfoProvider = Navigation.getInstance().getRenderingInfoProvider();
        int n3 = -1;
        if (renderingInfoProvider != null) {
            RenderingInfo renderingInfo = renderingInfoProvider.getResourceIdForPOIIcon(n, n2);
            if (renderingInfo != null) {
                n3 = renderingInfo.getResourceId();
            } else {
                Navigation.getLogChannel().log(10000, 263969);
            }
        } else {
            Navigation.getLogChannel().log(10000, 263970);
        }
        Navigation.getLogChannel().log(100000000, 263971, (long)n, (long)n2, (long)n3);
        return n3;
    }

    public static ExtRenderingInfo resolveStreetIconRessourceID(long l, int n) {
        RenderingInfoProvider renderingInfoProvider = Navigation.getInstance().getRenderingInfoProvider();
        ExtRenderingInfo extRenderingInfo = null;
        if (renderingInfoProvider != null) {
            extRenderingInfo = renderingInfoProvider.getRenderingInformationForRoadIcon((int)l, n);
            if (extRenderingInfo == null) {
                Navigation.getLogChannel().log(10000, 263972);
            }
        } else {
            Navigation.getLogChannel().log(10000, 263973);
        }
        return extRenderingInfo;
    }

    public static int resolveTMCIconRessourceID(long l, int n) {
        RenderingInfoProvider renderingInfoProvider = Navigation.getInstance().getRenderingInfoProvider();
        int n2 = -1;
        if (renderingInfoProvider != null) {
            RenderingInfo renderingInfo = renderingInfoProvider.getResourceIdForTMCEventIcon((int)l, n);
            if (renderingInfo != null) {
                n2 = renderingInfo.getResourceId();
            } else {
                Navigation.getLogChannel().log(10000, 263974);
            }
        } else {
            Navigation.getLogChannel().log(10000, 263975);
        }
        Navigation.getLogChannel().log(100000000, 263976, l, (long)n, (long)n2);
        return n2;
    }

    public static int getVehicleHeading() {
        int n;
        PosPosition posPosition = DSIResponseContainer.getInstance().getSoPosPosition();
        if (posPosition == null) {
            Navigation.getLogChannel().log(100000, 263977);
            n = 0;
        } else {
            n = posPosition.getHeading();
        }
        return n;
    }

    public static PosPosition getVehiclePosition() {
        PosPosition posPosition = DSIResponseContainer.getInstance().getSoPosPosition();
        if (posPosition == null) {
            Navigation.getLogChannel().log(100000, 263978);
        }
        return posPosition;
    }

    public static Location getVehicleCountryLocation() {
        String string = null;
        try {
            string = DSIResponseContainer.getInstance().getSoPosPositionDescription().getCountry();
        }
        catch (Exception exception) {
            string = null;
        }
        Location location = null;
        if (!Util.isEmpty(string)) {
            location = Location.createAndReturnCountryLocation(string);
        } else {
            Navigation.getLogChannel().log(100000, 263979);
            location = new Location();
        }
        return location;
    }

    public static int computeAbsoluteDirection(PosPosition posPosition, int n, int n2) {
        int n3;
        if (posPosition != null && posPosition.longitude != 0 && posPosition.latitude != 0) {
            double d = Util.wgs84ToDegree(posPosition.longitude);
            double d2 = Util.wgs84ToDegree(posPosition.latitude);
            double d3 = Util.wgs84ToDegree(n);
            double d4 = Util.wgs84ToDegree(n2);
            double d5 = Math.toRadians(d);
            double d6 = Math.toRadians(d2);
            double d7 = Math.toRadians(d3);
            double d8 = Math.toRadians(d4);
            double d9 = (d7 - d5) * Math.cos((d6 + d8) / 2.0);
            double d10 = d8 - d6;
            double d11 = Math.toDegrees(Math.atan2(d10, d9));
            d11 -= 90.0;
            d11 = (d11 + 360.0) % 360.0;
            n3 = Util.degreeToDirection(d11);
        } else {
            Navigation.getLogChannel().log(10000, 263980);
            n3 = 0;
        }
        return n3;
    }

    public static int degreeToDirection(double d) {
        return (int)(d * 256.0 / 360.0);
    }

    public static double wgs84ToDegree(int n) {
        int n2 = n / 0xB60B60;
        int n3 = (n %= 0xB60B60) / 198841;
        double d = (double)(n %= 198841) / 3314.0;
        double d2 = (double)n2 + ((double)n3 + d / 60.0) / 60.0;
        return d2;
    }

    public static int computeAirDistance(int n, int n2, int n3, int n4) {
        double d = Math.toRadians(Util.wgs84ToDegree(n));
        double d2 = Math.toRadians(Util.wgs84ToDegree(n2));
        double d3 = Math.toRadians(Util.wgs84ToDegree(n3));
        double d4 = Math.toRadians(Util.wgs84ToDegree(n4));
        int n5 = (int)(Math.acos(Math.sin(d2) * Math.sin(d4) + Math.cos(d2) * Math.cos(d4) * Math.cos(d - d3)) * 6371000.8);
        return n5;
    }

    public static LocationDescriptor getGeoCoordsFromLocation(Location location) {
        if (location == null || location.getLocation() == null) {
            return null;
        }
        LocationDescriptor[] locationDescriptorArray = location.getLocation();
        for (int i = 0; i < locationDescriptorArray.length; ++i) {
            if (locationDescriptorArray[i].selectionCriterion == 124) {
                return locationDescriptorArray[i];
            }
        }
        return null;
    }

    public static void setDescriptionOnLocation(Location location, String string) {
        if (location != null && string != null && string.length() > 0) {
            MMIInternalData mMIInternalData = new MMIInternalData(location);
            mMIInternalData.setValue("Title", string);
            mMIInternalData.setInLocation(location);
        }
    }

    public static void setPetrolStationFlag(Location location, boolean bl) {
        if (location != null) {
            MMIInternalData mMIInternalData = new MMIInternalData(location);
            if (bl) {
                mMIInternalData.setValue("Petrol", "Y");
            } else {
                mMIInternalData.removeKeyValuePair("Petrol");
            }
            mMIInternalData.setInLocation(location);
        }
    }

    public static boolean isPetrolStation(Location location) {
        boolean bl = false;
        String string;
        if (location != null && (string = location.getMmiInternalData()) != null && string.length() > 0) {
            MMIInternalData mMIInternalData = new MMIInternalData(string);
            String string2 = mMIInternalData.getValue("Petrol");
            bl = string2 != null && string2.length() > 0;
        }
        return bl;
    }

    public static int getCurrentMetricsSystem() {
        int n;
        switch (Distance.getSystemUnit()) {
            case 1: {
                n = 2;
                break;
            }
            case 2: {
                n = 3;
                break;
            }
            default: {
                n = 1;
            }
        }
        return n;
    }

    public static void resetMatchspeller(MatchspellerModelApp matchspellerModelApp, ListModelApp listModelApp) {
        Util.resetMatchspeller(matchspellerModelApp, listModelApp, DSIResponseContainer.getInstance().getLiCurrentLD());
    }

    public static void resetMatchspeller(MatchspellerModelApp matchspellerModelApp, ListModelApp listModelApp, Location location) {
        String string = null;
        if (location != null && Util.isEmpty(string = location.getCountryAbbreviation())) {
            Navigation.getLogChannel().log(100000, 263981, (Object)LocationFormatter.formatLocationShort(location));
            string = null;
        }
        Util.resetMatchspeller(matchspellerModelApp, listModelApp, string);
    }

    public static void resetMatchspeller(MatchspellerModelApp matchspellerModelApp, ListModelApp listModelApp, String string) {
        if (matchspellerModelApp != null) {
            Navigation.getLogChannel().log(10000000, 263982, (Object)string, (long)matchspellerModelApp.getID());
            matchspellerModelApp.clear();
            matchspellerModelApp.setMatchCount(-1);
            matchspellerModelApp.setCountryAbbreviation(string);
        }
        if (listModelApp != null) {
            listModelApp.clear();
        }
    }

    public static String stripNumber(String str) {
        int n;
        if (str != null && (n = str.length() - 1) > 0 && str.charAt(n--) == ')' && n > 0 && Character.isDigit(str.charAt(n--))) {
            while (n > 0 && Character.isDigit(str.charAt(n))) {
                --n;
            }
            if (n > 0 && str.charAt(n--) == '(' && str.charAt(n) == ' ') {
                return str.substring(0, n);
            }
        }
        return str;
    }

    public static String formatStringArray(String[] stringArray) {
        StringBuffer stringBuffer = new StringBuffer();
        Util.appendStringArray(stringBuffer, stringArray);
        return stringBuffer.toString();
    }

    public static void appendStringArray(StringBuffer stringBuffer, String[] stringArray) {
        if (stringBuffer != null) {
            if (stringArray != null && stringArray.length > 0) {
                int n = stringArray.length;
                stringBuffer.append('[');
                for (int i = 0; i < n - 1; ++i) {
                    stringBuffer.append(stringArray[i]).append(", ");
                }
                stringBuffer.append(stringArray[n - 1]).append(']');
            } else {
                stringBuffer.append("[]");
            }
        }
    }

    public static int mountPathToMediumID(final String s) {
        int n;
        if (s == null) {
            n = -1;
        }
        else if (s.startsWith("/mnt/nav/db")) {
            n = 0;
        }
        else if (s.startsWith("/fs/sd0")) {
            n = 1;
        }
        else if (s.startsWith("/mnt/sdcard1")) {
            n = 1;
        }
        else if (s.startsWith("/fs/sd1")) {
            n = 2;
        }
        else if (s.startsWith("/mnt/sdcard2")) {
            n = 2;
        }
        else if (s.startsWith("/fs/cd")) {
            n = 3;
        }
        else {
            n = -1;
        }
        return n;
    }
}

