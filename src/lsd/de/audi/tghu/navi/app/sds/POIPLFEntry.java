/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.sds;

import de.audi.tghu.navi.app.sds.PLFEntry;

class POIPLFEntry
extends PLFEntry {
    private int direction;
    private int distance;
    private boolean validCoordinates;
    private int longitide;
    private int latitude;
    private int iconIndex;
    private int iconSubindex;

    POIPLFEntry(String string, String string2, int n, int n2, String string3, int n3, int n4) {
        super(string, string2);
        int n5;
        this.direction = n;
        this.distance = n2 * 10;
        this.validCoordinates = false;
        if (string3 != null && string3.length() > 0 && (n5 = string3.indexOf(32)) != -1) {
            try {
                this.longitide = Integer.parseInt(string3.substring(0, n5));
                this.latitude = Integer.parseInt(string3.substring(n5 + 1, string3.length()));
                this.validCoordinates = true;
            }
            catch (NumberFormatException numberFormatException) {
                this.longitide = 0;
                this.latitude = 0;
            }
        }
        this.iconIndex = n3;
        this.iconSubindex = n4;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append(super.toString());
        stringBuffer.append("; dir: ").append(this.direction);
        stringBuffer.append("; dist: ").append(this.distance);
        stringBuffer.append("; geo: ").append(this.longitide).append(" | ").append(this.latitude);
        stringBuffer.append("; iconIndex: ").append(this.iconIndex);
        stringBuffer.append("; iconSubIndex: ").append(this.iconSubindex);
        return stringBuffer.toString();
    }

    int getIconIndex() {
        return this.iconIndex;
    }

    int getDirection() {
        return this.direction;
    }

    int getDistance() {
        return this.distance;
    }

    void setDistance(int n) {
        this.distance = n;
    }

    boolean hasValidCoordinates() {
        return this.validCoordinates;
    }

    int getLatitude() {
        return this.latitude;
    }

    int getLongitude() {
        return this.longitide;
    }

    int getIconSubindex() {
        return this.iconSubindex;
    }

    public static void main(String[] stringArray) {
        POIPLFEntry pOIPLFEntry = new POIPLFEntry("RESTAURANT", "RESTAURANT/t#46", 0, 0, "1234 5678", 46, 0);
        System.out.println("Indexes: " + pOIPLFEntry.getIconIndex() + ", " + pOIPLFEntry.getIconSubindex());
    }
}

