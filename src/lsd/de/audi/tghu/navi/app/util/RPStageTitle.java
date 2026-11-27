/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.TextUtil;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;

public class RPStageTitle {
    private static final int LLD_TEXT = 0;
    private static final int LLD_ICONTEXT = 1;

    public static ListCell[][] formatRPStage(Location location, boolean bl) {
        if (Util.isHURegion(1)) {
            return RPStageTitle.formatRPStageNAR(location, bl);
        }
        return RPStageTitle.formatRPStageECE(location, bl);
    }

    private static ListCell[][] formatRPStageECE(Location location, boolean bl) {
        String string = LocationFormatter.formatAddressbookTitle(location);
        String string2 = LocationFormatter.formatCountryAbbreviation(location);
        String string3 = LocationFormatter.formatCityTitle(location);
        String string4 = LocationFormatter.formatStreet(location);
        String string5 = LocationFormatter.formatHousenumber(location);
        String string6 = LocationFormatter.formatTownCenter(location);
        String string7 = LocationFormatter.formatJunction(location);
        int n = -1;
        String string8 = null;
        String string9 = null;
        StringBuffer stringBuffer = new StringBuffer();
        if (!Util.isEmpty(string) && bl) {
            stringBuffer.append(string);
            stringBuffer.append(", ");
        }
        if (location.getType() == 32768) {
            n = LocationFormatter.getIconRessourceID(location);
            String string10 = LocationFormatter.formatPOIName(location);
            stringBuffer.append(string10);
            string8 = stringBuffer.toString();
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
            string9 = stringBuffer.toString();
        } else {
            if (!Util.isEmpty(string2)) {
                stringBuffer.append("(");
                stringBuffer.append(string2);
                stringBuffer.append(")");
                stringBuffer.append(" ");
            }
            if (!Util.isEmpty(string3)) {
                stringBuffer.append(string3);
                string8 = stringBuffer.toString();
                String string11 = LocationFormatter.formatGeocoordinates(location);
                stringBuffer = new StringBuffer();
                if (!Util.isEmpty(string4)) {
                    stringBuffer.append(string4);
                    if (!Util.isEmpty(string7)) {
                        stringBuffer.append(", ");
                        stringBuffer.append(string7);
                    } else if (!Util.isEmpty(string5)) {
                        stringBuffer.append(" ");
                        stringBuffer.append(string5);
                    }
                } else if (!Util.isEmpty(string6)) {
                    stringBuffer.append(string6);
                } else if (!Util.isEmpty(string11)) {
                    stringBuffer.append(string11);
                } else {
                    stringBuffer.append(TextUtil.getCenterName());
                }
                string9 = stringBuffer.toString();
            } else {
                String string12 = LocationFormatter.formatLatitude(location);
                if (!Util.isEmpty(string12)) {
                    stringBuffer.append(string12);
                }
                string8 = stringBuffer.toString();
                stringBuffer = new StringBuffer();
                String string13 = LocationFormatter.formatLongitude(location);
                if (!Util.isEmpty(string13)) {
                    stringBuffer.append(string13);
                }
                string9 = stringBuffer.toString();
            }
        }
        return RPStageTitle.fillListCells(n, string8, string9);
    }

    private static ListCell[][] formatRPStageNAR(Location location, boolean bl) {
        String string = LocationFormatter.formatAddressbookTitle(location);
        String string2 = LocationFormatter.formatCityTitle(location);
        String string3 = LocationFormatter.formatStreet(location);
        String string4 = LocationFormatter.formatHousenumber(location);
        String string5 = LocationFormatter.formatTownCenter(location);
        String string6 = LocationFormatter.formatJunction(location);
        int n = -1;
        String string7 = null;
        String string8 = null;
        StringBuffer stringBuffer = new StringBuffer();
        if (!Util.isEmpty(string) && bl) {
            stringBuffer.append(string);
            stringBuffer.append(", ");
        }
        if (location.getType() == 32768) {
            n = LocationFormatter.getIconRessourceID(location);
            String string9 = LocationFormatter.formatPOIName(location);
            stringBuffer.append(string9);
            string7 = stringBuffer.toString();
            stringBuffer = new StringBuffer();
            if (!Util.isEmpty(string3)) {
                if (!Util.isEmpty(string4)) {
                    stringBuffer.append(string4);
                    stringBuffer.append(" ");
                }
                stringBuffer.append(string3);
                stringBuffer.append(", ");
            }
            if (!Util.isEmpty(string2)) {
                stringBuffer.append(string2);
            }
            string8 = stringBuffer.toString();
        } else if (!Util.isEmpty(string3)) {
            if (!Util.isEmpty(string4)) {
                stringBuffer.append(string4);
                stringBuffer.append(" ");
                stringBuffer.append(string3);
            } else if (!Util.isEmpty(string6)) {
                stringBuffer.append(string3);
                stringBuffer.append(", ");
                stringBuffer.append(string6);
            } else {
                stringBuffer.append(string3);
            }
            string7 = stringBuffer.toString();
            stringBuffer = new StringBuffer();
            if (!Util.isEmpty(string2)) {
                stringBuffer.append(string2);
            }
            string8 = stringBuffer.toString();
        } else if (!Util.isEmpty(string2)) {
            String string10 = LocationFormatter.formatGeocoordinates(location);
            if (!Util.isEmpty(string5)) {
                stringBuffer.append(string5);
                string7 = stringBuffer.toString();
                string8 = string2;
            } else if (!Util.isEmpty(string10)) {
                stringBuffer.append(string2);
                string7 = stringBuffer.toString();
                string8 = string10;
            } else {
                stringBuffer.append(TextUtil.getCenterName());
                string7 = stringBuffer.toString();
                string8 = string2;
            }
        } else {
            String string11 = LocationFormatter.formatLatitude(location);
            if (!Util.isEmpty(string11)) {
                stringBuffer.append(string11);
            }
            string7 = stringBuffer.toString();
            stringBuffer = new StringBuffer();
            String string12 = LocationFormatter.formatLongitude(location);
            if (!Util.isEmpty(string12)) {
                stringBuffer.append(string12);
            }
            string8 = stringBuffer.toString();
        }
        return RPStageTitle.fillListCells(n, string7, string8);
    }

    private static ListCell[][] fillListCells(int n, String string, String string2) {
        ListCell[] listCellArray = new ListCell[3];
        ListCell[] listCellArray2 = new ListCell[3];
        if (n != -1) {
            listCellArray[0] = new IconCell(n);
            listCellArray[1] = new TextListCell(string);
            listCellArray[2] = new IntegerListCell(1);
        } else {
            listCellArray[0] = null;
            listCellArray[1] = new TextListCell(string);
            listCellArray[2] = new IntegerListCell(0);
        }
        listCellArray2[0] = null;
        listCellArray2[1] = new TextListCell(string2);
        listCellArray2[2] = new IntegerListCell(0);
        return new ListCell[][]{listCellArray, listCellArray2};
    }
}

