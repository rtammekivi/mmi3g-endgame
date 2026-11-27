/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp.maptmc;

public class MapTmcMessage {
    private long messageID;
    private boolean onRoute;
    private String directionOfRoad1;
    private String directionOfRoad2;
    private String startLocation;
    private String endLocation;
    private String[] eventText;
    private boolean bidirectional;
    private long geoPosLongitude;
    private long geoPosLatitude;
    private long messageCount;

    public MapTmcMessage(long l, String string, String string2, String string3, String string4, String[] stringArray, boolean bl, boolean bl2, long l2, long l3, long l4) {
        this.messageID = l;
        this.directionOfRoad1 = string;
        this.directionOfRoad2 = string2;
        this.startLocation = string3;
        this.endLocation = string4;
        this.eventText = stringArray;
        this.onRoute = bl;
        this.bidirectional = bl2;
        this.geoPosLongitude = l2;
        this.geoPosLatitude = l3;
        this.messageCount = l4;
    }

    public String getDirectionOfRoad1() {
        return this.directionOfRoad1;
    }

    public String getDirectionOfRoad2() {
        return this.directionOfRoad2;
    }

    public String getEndLocation() {
        return this.endLocation;
    }

    public String[] getEventText() {
        return this.eventText;
    }

    public long getGeoPosLatitude() {
        return this.geoPosLatitude;
    }

    public long getGeoPosLongitude() {
        return this.geoPosLongitude;
    }

    public boolean isOnRoute() {
        return this.onRoute;
    }

    public boolean isBidirectional() {
        return this.bidirectional;
    }

    public long getMessageCount() {
        return this.messageCount;
    }

    public long getMessageID() {
        return this.messageID;
    }

    public String getStartLocation() {
        return this.startLocation;
    }
}

