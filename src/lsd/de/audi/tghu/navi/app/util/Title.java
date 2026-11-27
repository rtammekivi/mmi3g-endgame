/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.TextUtil;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;

public class Title {
    private static final char ICON_MARKER = '@';
    private static final char ICON_SEPARATOR = '|';
    private String defaultTitle;
    private boolean icon;
    private int iconIndex;
    private int subIndex;
    private int additionalFlags;

    public Title(String string) {
        this.initializeTitle(string);
    }

    public Title(Location location, boolean bl) {
        this.initializeTitle(location, bl);
    }

    public String getDefaultTitle() {
        return this.defaultTitle;
    }

    public boolean hasIcon() {
        return this.icon;
    }

    public int getIconIndex() {
        return this.iconIndex;
    }

    public int getSubIndex() {
        return this.subIndex;
    }

    public int getAdditionalFlags() {
        return this.additionalFlags;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        if (this.hasIcon()) {
            stringBuffer.append('@');
            stringBuffer.append(this.iconIndex);
            stringBuffer.append('|');
            stringBuffer.append(this.subIndex);
            stringBuffer.append('|');
            stringBuffer.append(this.additionalFlags);
            stringBuffer.append('|');
        }
        stringBuffer.append(this.defaultTitle);
        return stringBuffer.toString();
    }

    private final void initializeTitle(final String defaultTitle) {
        if (defaultTitle == null || defaultTitle.length() == 0) {
            Navigation.getLogChannel().log(100000, 263950, defaultTitle);
            this.defaultTitle = "";
            this.icon = false;
            return;
        }
        this.icon = (defaultTitle.charAt(0) == '@');
        if (this.icon) {
            int n = 1;
            for (int n2 = defaultTitle.indexOf(124, n), n3 = 0; n3 < 3 && n2 >= 0; ++n3, n = n2 + 1, n2 = defaultTitle.indexOf(124, n)) {
                final int integer = Util.parseInteger(defaultTitle.substring(n, n2));
                if (n3 == 0) {
                    this.iconIndex = integer;
                }
                else if (n3 == 1) {
                    this.subIndex = integer;
                }
                else {
                    this.additionalFlags = integer;
                }
            }
            this.defaultTitle = defaultTitle.substring(n);
        }
        else {
            this.defaultTitle = defaultTitle;
        }
    }

    private final void initializeTitle(Location location, boolean bl) {
        this.icon = false;
        if (location.getType() == 32768) {
            this.iconIndex = location.getIconIndex();
            this.subIndex = location.getSubIconIndex();
            this.additionalFlags = location.getAdditionalFlags();
            this.icon = this.iconIndex != 0;
        }
        StringBuffer stringBuffer = new StringBuffer();
        String string;
        if (bl && !Util.isEmpty(string = LocationFormatter.formatAddressbookTitle(location))) {
            stringBuffer.append(string);
            stringBuffer.append(" ");
        }
        stringBuffer.append(this.formatDefaultTitle(location));
        this.defaultTitle = stringBuffer.toString();
    }

    private String formatDefaultTitle(Location location) {
        if (Util.isHURegion(1)) {
            return this.formatDefaultTitleNAR(location);
        }
        return this.formatDefaultTitleECE(location);
    }

    private String formatDefaultTitleECE(Location location) {
        String string2;
        string2 = LocationFormatter.formatCountryAbbreviation(location);
        String string3 = LocationFormatter.formatCity(location);
        String string4 = LocationFormatter.formatStreet(location);
        String string5 = LocationFormatter.formatHousenumber(location);
        String string6 = LocationFormatter.formatJunction(location);
        String string7 = LocationFormatter.formatTownCenter(location);
        StringBuffer stringBuffer = new StringBuffer();
        String string;
        if (location.getType() == 32768) {
            string = LocationFormatter.formatPOIName(location);
            stringBuffer.append(string);
            stringBuffer.append(", ");
        }
        if (!Util.isEmpty(string2)) {
            stringBuffer.append('(');
            stringBuffer.append(string2);
            stringBuffer.append(") ");
        }
        if (location.getType() == 32768) {
            if (!Util.isEmpty(string3)) {
                stringBuffer.append(string3);
            }
        } else {
            string = LocationFormatter.formatGeocoordinates(location);
            if (!Util.isEmpty(string3)) {
                stringBuffer.append(string3);
                if (!Util.isEmpty(string4)) {
                    stringBuffer.append(", ");
                    stringBuffer.append(string4);
                    if (!Util.isEmpty(string5)) {
                        stringBuffer.append(" ");
                        stringBuffer.append(string5);
                    } else if (!Util.isEmpty(string6)) {
                        stringBuffer.append(", ");
                        stringBuffer.append(string6);
                    }
                } else if (!Util.isEmpty(string7)) {
                    stringBuffer.append(", ");
                    stringBuffer.append(string7);
                } else if (!Util.isEmpty(string)) {
                    stringBuffer.append(", ");
                    stringBuffer.append(string);
                } else {
                    stringBuffer.append(", ");
                    stringBuffer.append(TextUtil.getCenterName());
                }
            } else if (!Util.isEmpty(string)) {
                stringBuffer.append(string);
            }
        }
        return stringBuffer.toString();
    }

    private String formatDefaultTitleNAR(Location location) {
        String string = LocationFormatter.formatCity(location);
        String string2 = LocationFormatter.formatStreet(location);
        String string3 = LocationFormatter.formatHousenumber(location);
        String string4 = LocationFormatter.formatJunction(location);
        String string5 = LocationFormatter.formatTownCenter(location);
        StringBuffer stringBuffer = new StringBuffer();
        if (location.getType() == 32768) {
            String string6 = LocationFormatter.formatPOIName(location);
            stringBuffer.append(string6);
            if (!Util.isEmpty(string)) {
                stringBuffer.append(", ");
                stringBuffer.append(string);
            }
        } else {
            String string7 = LocationFormatter.formatGeocoordinates(location);
            if (!Util.isEmpty(string2)) {
                if (!Util.isEmpty(string3)) {
                    stringBuffer.append(string3);
                    stringBuffer.append(" ");
                    stringBuffer.append(string2);
                } else if (!Util.isEmpty(string4)) {
                    stringBuffer.append(string2);
                    stringBuffer.append(", ");
                    stringBuffer.append(string4);
                } else {
                    stringBuffer.append(string2);
                }
                if (!Util.isEmpty(string)) {
                    stringBuffer.append(", ");
                    stringBuffer.append(string);
                }
            } else if (!Util.isEmpty(string)) {
                if (!Util.isEmpty(string5)) {
                    stringBuffer.append(string5);
                    stringBuffer.append(", ");
                    stringBuffer.append(string);
                } else if (!Util.isEmpty(string7)) {
                    stringBuffer.append(string);
                    stringBuffer.append(", ");
                    stringBuffer.append(string7);
                } else {
                    stringBuffer.append(TextUtil.getCenterName());
                    stringBuffer.append(", ");
                    stringBuffer.append(string);
                }
            } else if (!Util.isEmpty(string7)) {
                stringBuffer.append(string7);
            }
        }
        return stringBuffer.toString();
    }
}

