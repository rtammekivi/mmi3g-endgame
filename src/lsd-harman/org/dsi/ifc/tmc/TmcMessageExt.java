// 
// Decompiled by Procyon v0.6.0
// 

package org.dsi.ifc.tmc;

import java.io.StringWriter;

public class TmcMessageExt
{
    public long messageID;
    public long streetSignId;
    public String directionOfRoad1;
    public String directionOfRoad2;
    public String startLocation;
    public String endLocation;
    public String[] eventText;
    public int[] iconListId;
    public boolean onRoute;
    public long eventAverageSpeed;
    public long eventDuration;
    public boolean isBidirectional;
    public boolean hasGeoPos;
    public long geoPosLongitude;
    public long geoPosLatitude;
    public long eventDelay;
    public long distanceToEvent;
    public long messageCount;
    public long versionInfo;
    public long attentionPoint1;
    public long attentionPoint2;
    public String providerName;
    public long timeStamp;
    public String roadName;
    public boolean isArea;
    public boolean shouldBeAnnounced;
    public String roadNumber;
    public boolean urbanFlag;
    public long reserved;
    public long locationID;
    public String urgent;
    public short countryCodeTMC;
    public String roadClass;
    public int[] eventCode;
    public String rawData;
    public long affectedRoadLength;
    
    public TmcMessageExt() {
        this.messageID = 0L;
        this.streetSignId = 0L;
        this.directionOfRoad1 = null;
        this.directionOfRoad2 = null;
        this.startLocation = null;
        this.endLocation = null;
        this.eventText = null;
        this.iconListId = null;
        this.onRoute = false;
        this.eventAverageSpeed = 0L;
        this.eventDuration = 0L;
        this.isBidirectional = false;
        this.hasGeoPos = false;
        this.geoPosLongitude = 0L;
        this.geoPosLatitude = 0L;
        this.eventDelay = 0L;
        this.distanceToEvent = 0L;
        this.messageCount = 0L;
        this.versionInfo = 0L;
        this.attentionPoint1 = 0L;
        this.attentionPoint2 = 0L;
        this.providerName = null;
        this.timeStamp = 0L;
        this.roadName = null;
        this.isArea = false;
        this.shouldBeAnnounced = false;
        this.roadNumber = null;
        this.urbanFlag = false;
        this.reserved = 0L;
        this.locationID = 0L;
        this.urgent = null;
        this.countryCodeTMC = 0;
        this.roadClass = null;
        this.eventCode = null;
        this.rawData = null;
        this.affectedRoadLength = 0L;
    }
    
    public TmcMessageExt(final long messageID, final long streetSignId, final String directionOfRoad1, final String directionOfRoad2, final String startLocation, final String endLocation, final String[] eventText, final int[] iconListId, final boolean onRoute, final long eventAverageSpeed, final long eventDuration, final boolean isBidirectional, final boolean hasGeoPos, final long geoPosLongitude, final long geoPosLatitude, final long eventDelay, final long distanceToEvent, final long messageCount, final long versionInfo, final long attentionPoint1, final long attentionPoint2, final String providerName, final long timeStamp, final String roadName, final boolean isArea, final boolean shouldBeAnnounced, final String roadNumber, final boolean urbanFlag, final long reserved, final long locationID, final String urgent, final short countryCodeTMC, final String roadClass, final int[] eventCode, final String rawData, final long affectedRoadLength) {
        this.messageID = messageID;
        this.streetSignId = streetSignId;
        this.directionOfRoad1 = directionOfRoad1;
        this.directionOfRoad2 = directionOfRoad2;
        this.startLocation = startLocation;
        this.endLocation = endLocation;
        this.eventText = eventText;
        this.iconListId = iconListId;
        this.onRoute = onRoute;
        this.eventAverageSpeed = eventAverageSpeed;
        this.eventDuration = eventDuration;
        this.isBidirectional = isBidirectional;
        this.hasGeoPos = hasGeoPos;
        this.geoPosLongitude = geoPosLongitude;
        this.geoPosLatitude = geoPosLatitude;
        this.eventDelay = eventDelay;
        this.distanceToEvent = distanceToEvent;
        this.messageCount = messageCount;
        this.versionInfo = versionInfo;
        this.attentionPoint1 = attentionPoint1;
        this.attentionPoint2 = attentionPoint2;
        this.providerName = providerName;
        this.timeStamp = timeStamp;
        this.roadName = roadName;
        this.isArea = isArea;
        this.shouldBeAnnounced = shouldBeAnnounced;
        this.roadNumber = roadNumber;
        this.urbanFlag = urbanFlag;
        this.reserved = reserved;
        this.locationID = locationID;
        this.urgent = urgent;
        this.countryCodeTMC = countryCodeTMC;
        this.roadClass = roadClass;
        this.eventCode = eventCode;
        this.rawData = rawData;
        this.affectedRoadLength = affectedRoadLength;
    }
    
    public long getMessageID() {
        return this.messageID;
    }
    
    public long getStreetSignId() {
        return this.streetSignId;
    }
    
    public String getDirectionOfRoad1() {
        return this.directionOfRoad1;
    }
    
    public String getDirectionOfRoad2() {
        return this.directionOfRoad2;
    }
    
    public String getStartLocation() {
        return this.startLocation;
    }
    
    public String getEndLocation() {
        return this.endLocation;
    }
    
    public String[] getEventText() {
        return this.eventText;
    }
    
    public int[] getIconListId() {
        return this.iconListId;
    }
    
    public boolean isOnRoute() {
        return this.onRoute;
    }
    
    public long getEventAverageSpeed() {
        return this.eventAverageSpeed;
    }
    
    public long getEventDuration() {
        return this.eventDuration;
    }
    
    public boolean isIsBidirectional() {
        return this.isBidirectional;
    }
    
    public boolean isHasGeoPos() {
        return this.hasGeoPos;
    }
    
    public long getGeoPosLongitude() {
        return this.geoPosLongitude;
    }
    
    public long getGeoPosLatitude() {
        return this.geoPosLatitude;
    }
    
    public long getEventDelay() {
        return this.eventDelay;
    }
    
    public long getDistanceToEvent() {
        return this.distanceToEvent;
    }
    
    public long getMessageCount() {
        return this.messageCount;
    }
    
    public long getVersionInfo() {
        return this.versionInfo;
    }
    
    public long getAttentionPoint1() {
        return this.attentionPoint1;
    }
    
    public long getAttentionPoint2() {
        return this.attentionPoint2;
    }
    
    public String getProviderName() {
        return this.providerName;
    }
    
    public long getTimeStamp() {
        return this.timeStamp;
    }
    
    public String getRoadName() {
        return this.roadName;
    }
    
    public boolean isIsArea() {
        return this.isArea;
    }
    
    public boolean isShouldBeAnnounced() {
        return this.shouldBeAnnounced;
    }
    
    public String getRoadNumber() {
        return this.roadNumber;
    }
    
    public boolean isUrbanFlag() {
        return this.urbanFlag;
    }
    
    public long getReserved() {
        return this.reserved;
    }
    
    public long getLocationID() {
        return this.locationID;
    }
    
    public String getUrgent() {
        return this.urgent;
    }
    
    public short getCountryCodeTMC() {
        return this.countryCodeTMC;
    }
    
    public String getRoadClass() {
        return this.roadClass;
    }
    
    public int[] getEventCode() {
        return this.eventCode;
    }
    
    public String getRawData() {
        return this.rawData;
    }
    
    public long getAffectedRoadLength() {
        return this.affectedRoadLength;
    }
    
    public String toString() {
        final StringWriter stringWriter = new StringWriter();
        stringWriter.write("TmcMessageExt(");
        stringWriter.write(String.valueOf(this.messageID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.streetSignId));
        stringWriter.write(",");
        stringWriter.write(this.directionOfRoad1);
        stringWriter.write(",");
        stringWriter.write(this.directionOfRoad2);
        stringWriter.write(",");
        stringWriter.write(this.startLocation);
        stringWriter.write(",");
        stringWriter.write(this.endLocation);
        stringWriter.write(",");
        if (null == this.eventText) {
            stringWriter.write("<null>");
        }
        else {
            for (int i = 0; i < this.eventText.length; ++i) {
                stringWriter.write(String.valueOf(this.eventText[i]));
            }
        }
        stringWriter.write(",");
        if (null == this.iconListId) {
            stringWriter.write("<null>");
        }
        else {
            for (int j = 0; j < this.iconListId.length; ++j) {
                stringWriter.write(String.valueOf(this.iconListId[j]));
            }
        }
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.onRoute));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.eventAverageSpeed));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.eventDuration));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.isBidirectional));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.hasGeoPos));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.geoPosLongitude));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.geoPosLatitude));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.eventDelay));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.distanceToEvent));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.messageCount));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.versionInfo));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.attentionPoint1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.attentionPoint2));
        stringWriter.write(",");
        stringWriter.write(this.providerName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.timeStamp));
        stringWriter.write(",");
        stringWriter.write(this.roadName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.isArea));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.shouldBeAnnounced));
        stringWriter.write(",");
        stringWriter.write(this.roadNumber);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.urbanFlag));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.reserved));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.locationID));
        stringWriter.write(",");
        stringWriter.write(this.urgent);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.countryCodeTMC));
        stringWriter.write(",");
        stringWriter.write(this.roadClass);
        stringWriter.write(",");
        if (null == this.eventCode) {
            stringWriter.write("<null>");
        }
        else {
            for (int k = 0; k < this.eventCode.length; ++k) {
                stringWriter.write(String.valueOf(this.eventCode[k]));
            }
        }
        stringWriter.write(",");
        stringWriter.write(this.rawData);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.affectedRoadLength));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}
