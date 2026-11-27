/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.PhoneGateway;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.NavInfoConstants;
import de.audi.tghu.navi.app.util.TextUtil;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;

public class NavInfoTitle
implements NavInfoConstants {
    public static ListCell[][] formatDestinationData(Location location) {
        ListCell[][] listCellArray = new ListCell[3][6];
        if (Util.isHURegion(1)) {
            NavInfoTitle.formatDestinationDataNAR(location, listCellArray);
        } else {
            NavInfoTitle.formatDestinationDataECE(location, listCellArray);
        }
        return listCellArray;
    }

    private static void formatDestinationDataECE(Location location, ListCell[][] listCellArray) {
        String string = LocationFormatter.formatAddressbookTitle(location);
        String string2 = LocationFormatter.formatCountryAbbreviation(location);
        String string3 = LocationFormatter.formatCityTitle(location);
        String string4 = LocationFormatter.formatStreet(location);
        String string5 = LocationFormatter.formatHousenumber(location);
        String string6 = LocationFormatter.formatTownCenter(location);
        String string7 = LocationFormatter.formatJunction(location);
        StringBuffer stringBuffer = new StringBuffer();
        if (!Util.isEmpty(string)) {
            stringBuffer.append(string).append(", ");
        }
        if (location.getType() == 32768) {
            String string8 = LocationFormatter.formatPOIName(location);
            stringBuffer.append(string8);
            String string9 = stringBuffer.toString();
            stringBuffer = new StringBuffer();
            if (!Util.isEmpty(string2)) {
                stringBuffer.append("(");
                stringBuffer.append(string2);
                stringBuffer.append(")");
                stringBuffer.append(" ");
            }
            if (!Util.isEmpty(string3)) {
                stringBuffer.append(string3);
            }
            if (!Util.isEmpty(string4)) {
                stringBuffer.append(", ");
                stringBuffer.append(string4);
            }
            if (!Util.isEmpty(string5)) {
                stringBuffer.append(" ");
                stringBuffer.append(string5);
            }
            String string10 = stringBuffer.toString();
            int n = LocationFormatter.getIconRessourceID(location);
            String string11 = LocationFormatter.formatPhonenumber(location);
            NavInfoTitle.appendIconLabel(n, string9, listCellArray, 0);
            NavInfoTitle.appendLabel(string10, listCellArray, 1);
            NavInfoTitle.appendPhoneLabel(string11, listCellArray, 2);
        } else {
            if (!Util.isEmpty(string2)) {
                stringBuffer.append("(");
                stringBuffer.append(string2);
                stringBuffer.append(")");
                stringBuffer.append(" ");
            }
            if (!Util.isEmpty(string3)) {
                stringBuffer.append(string3);
                String string12 = stringBuffer.toString();
                NavInfoTitle.appendLabel(string12, listCellArray, 0);
                String string13 = LocationFormatter.formatGeocoordinates(location);
                if (!Util.isEmpty(string4)) {
                    NavInfoTitle.appendLabel(string4, listCellArray, 1);
                    if (!Util.isEmpty(string7)) {
                        NavInfoTitle.appendLabel(string7, listCellArray, 2);
                    } else if (!Util.isEmpty(string5)) {
                        NavInfoTitle.appendLabel(string5, listCellArray, 2);
                    } else if (!Util.isEmpty(string13)) {
                        NavInfoTitle.appendLabel(string13, listCellArray, 2);
                    } else {
                        NavInfoTitle.appendEmptyLine(listCellArray, 2);
                    }
                } else if (!Util.isEmpty(string6)) {
                    NavInfoTitle.appendLabel(string6, listCellArray, 1);
                    NavInfoTitle.appendEmptyLine(listCellArray, 2);
                } else if (!Util.isEmpty(string13)) {
                    NavInfoTitle.appendLatitude(location, listCellArray, 1);
                    NavInfoTitle.appendLongitude(location, listCellArray, 2);
                } else {
                    NavInfoTitle.appendLabel(TextUtil.getCenterName(), listCellArray, 1);
                    NavInfoTitle.appendEmptyLine(listCellArray, 2);
                }
            } else {
                String string14 = stringBuffer.toString();
                if (!Util.isEmpty(string14)) {
                    NavInfoTitle.appendLabel(string14, listCellArray, 0);
                    NavInfoTitle.appendLatitude(location, listCellArray, 1);
                    NavInfoTitle.appendLongitude(location, listCellArray, 2);
                } else {
                    NavInfoTitle.appendLatitude(location, listCellArray, 0);
                    NavInfoTitle.appendLongitude(location, listCellArray, 1);
                    NavInfoTitle.appendEmptyLine(listCellArray, 2);
                }
            }
        }
    }

    private static void formatDestinationDataNAR(Location location, ListCell[][] listCellArray) {
        String string = LocationFormatter.formatAddressbookTitle(location);
        String string2 = LocationFormatter.formatCityTitle(location);
        String string3 = LocationFormatter.formatStreet(location);
        String string4 = LocationFormatter.formatHousenumber(location);
        String string5 = LocationFormatter.formatTownCenter(location);
        String string6 = LocationFormatter.formatJunction(location);
        StringBuffer stringBuffer = new StringBuffer();
        if (!Util.isEmpty(string)) {
            stringBuffer.append(string).append(", ");
        }
        if (location.getType() == 32768) {
            String string7 = LocationFormatter.formatPOIName(location);
            stringBuffer.append(string7);
            String string8 = stringBuffer.toString();
            stringBuffer = new StringBuffer();
            if (!Util.isEmpty(string4)) {
                stringBuffer.append(string4);
                stringBuffer.append(" ");
            }
            if (!Util.isEmpty(string3)) {
                stringBuffer.append(string3);
                stringBuffer.append(", ");
            }
            if (!Util.isEmpty(string2)) {
                stringBuffer.append(string2);
            }
            String string9 = stringBuffer.toString();
            int n = LocationFormatter.getIconRessourceID(location);
            String string10 = LocationFormatter.formatPhonenumber(location);
            NavInfoTitle.appendIconLabel(n, string8, listCellArray, 0);
            NavInfoTitle.appendLabel(string9, listCellArray, 1);
            NavInfoTitle.appendPhoneLabel(string10, listCellArray, 2);
        } else {
            String string11 = LocationFormatter.formatGeocoordinates(location);
            if (!Util.isEmpty(string3)) {
                String string14;
                String string13;
                String string12;
                if (!Util.isEmpty(string4)) {
                    stringBuffer.append(string4);
                    stringBuffer.append(" ");
                }
                stringBuffer.append(string3);
                string14 = stringBuffer.toString();
                if (!Util.isEmpty(string6)) {
                    string13 = string6;
                    string12 = string2;
                } else if (!Util.isEmpty(string5)) {
                    string13 = string5;
                    string12 = string2;
                } else if (!Util.isEmpty(string11)) {
                    string13 = string2;
                    string12 = string11;
                } else {
                    string13 = string2;
                    string12 = "";
                }
                NavInfoTitle.appendLabel(string14, listCellArray, 0);
                NavInfoTitle.appendLabel(string13, listCellArray, 1);
                NavInfoTitle.appendLabel(string12, listCellArray, 2);
            } else if (!Util.isEmpty(string2)) {
                if (!Util.isEmpty(string5)) {
                    stringBuffer.append(string5);
                    String string15 = stringBuffer.toString();
                    NavInfoTitle.appendLabel(string15, listCellArray, 0);
                    NavInfoTitle.appendLabel(string2, listCellArray, 1);
                    NavInfoTitle.appendEmptyLine(listCellArray, 2);
                } else if (!Util.isEmpty(string11)) {
                    stringBuffer.append(string2);
                    String string16 = stringBuffer.toString();
                    NavInfoTitle.appendLabel(string16, listCellArray, 0);
                    NavInfoTitle.appendLatitude(location, listCellArray, 1);
                    NavInfoTitle.appendLongitude(location, listCellArray, 2);
                } else {
                    stringBuffer.append(TextUtil.getCenterName());
                    String string17 = stringBuffer.toString();
                    NavInfoTitle.appendLabel(string17, listCellArray, 0);
                    NavInfoTitle.appendLabel(string2, listCellArray, 1);
                    NavInfoTitle.appendEmptyLine(listCellArray, 2);
                }
            } else {
                String string18 = stringBuffer.toString();
                if (!Util.isEmpty(string18)) {
                    NavInfoTitle.appendLabel(string18, listCellArray, 0);
                    NavInfoTitle.appendLatitude(location, listCellArray, 1);
                    NavInfoTitle.appendLongitude(location, listCellArray, 2);
                } else {
                    NavInfoTitle.appendLatitude(location, listCellArray, 0);
                    NavInfoTitle.appendLongitude(location, listCellArray, 1);
                    NavInfoTitle.appendEmptyLine(listCellArray, 2);
                }
            }
        }
    }

    private static void appendLatitude(Location location, ListCell[][] listCellArray, int n) {
        String string = LocationFormatter.formatLatitude(location);
        NavInfoTitle.appendDegree(string, 2, listCellArray, n);
    }

    private static void appendLongitude(Location location, ListCell[][] listCellArray, int n) {
        String string = LocationFormatter.formatLongitude(location);
        NavInfoTitle.appendDegree(string, 4, listCellArray, n);
    }

    private static void appendDegree(String string, int n, ListCell[][] listCellArray, int n2) {
        if (!Util.isEmpty(string)) {
            NavInfoTitle.appendTextLabel(n, string, listCellArray, n2);
        } else {
            NavInfoTitle.appendEmptyLine(listCellArray, n2);
        }
    }

    private static void appendLabel(String string, ListCell[][] listCellArray, int n) {
        listCellArray[n][0] = new TextListCell(string);
        listCellArray[n][1] = new IntegerListCell(string.length() > 0 ? 1 : 0);
        listCellArray[n][2] = null;
        listCellArray[n][3] = null;
        listCellArray[n][4] = null;
        listCellArray[n][5] = new IntegerListCell(6);
    }

    private static void appendTextLabel(int n, String string, ListCell[][] listCellArray, int n2) {
        listCellArray[n2][0] = new TextListCell(string);
        listCellArray[n2][1] = new IntegerListCell(1);
        listCellArray[n2][2] = null;
        listCellArray[n2][3] = null;
        listCellArray[n2][4] = new IntegerListCell(n);
        listCellArray[n2][5] = new IntegerListCell(2);
    }

    private static void appendIconLabel(int n, String string, ListCell[][] listCellArray, int n2) {
        listCellArray[n2][0] = new TextListCell(string);
        listCellArray[n2][1] = new IntegerListCell(1);
        listCellArray[n2][2] = null;
        listCellArray[n2][3] = new IconCell(n);
        listCellArray[n2][4] = null;
        listCellArray[n2][5] = new IntegerListCell(7);
    }

    private static void appendPhoneLabel(String string, ListCell[][] listCellArray, int n) {
        if (!Util.isEmpty(string)) {
            listCellArray[n][0] = new TextListCell(string);
            listCellArray[n][1] = new IntegerListCell(PhoneGateway.getInstance().phoneReady() ? 1 : 0);
            listCellArray[n][2] = null;
            listCellArray[n][3] = null;
            listCellArray[n][4] = new IntegerListCell(9);
            listCellArray[n][5] = new IntegerListCell(8);
        } else {
            NavInfoTitle.appendEmptyLine(listCellArray, n);
        }
    }

    private static void appendEmptyLine(ListCell[][] listCellArray, int n) {
        listCellArray[n][0] = null;
        listCellArray[n][1] = new IntegerListCell(1);
        listCellArray[n][2] = null;
        listCellArray[n][3] = null;
        listCellArray[n][4] = new IntegerListCell(0);
        listCellArray[n][5] = new IntegerListCell(9);
    }
}

