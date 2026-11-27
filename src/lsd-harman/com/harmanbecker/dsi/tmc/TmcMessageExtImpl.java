/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tmc;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.tmc.TmcMessageExt;

public final class TmcMessageExtImpl
extends TmcMessageExt
implements DSIStreamElement {
    public TmcMessageExtImpl() {
    }

    public TmcMessageExtImpl(long l, long l2, String string, String string2, String string3, String string4, String[] stringArray, int[] nArray, boolean bl, long l3, long l4, boolean bl2, boolean bl3, long l5, long l6, long l7, long l8, long l9, long l10, long l11, long l12, String string5, long l13, String string6, boolean bl4, boolean bl5, String string7, boolean bl6, long l14, long l15, String string8, short s, String string9, int[] nArray2, String string10, long l16) {
        super(l, l2, string, string2, string3, string4, stringArray, nArray, bl, l3, l4, bl2, bl3, l5, l6, l7, l8, l9, l10, l11, l12, string5, l13, string6, bl4, bl5, string7, bl6, l14, l15, string8, s, string9, nArray2, string10, l16);
    }

    public TmcMessageExtImpl(TmcMessageExt tmcMessageExt) {
        super(tmcMessageExt.messageID, tmcMessageExt.streetSignId, tmcMessageExt.directionOfRoad1, tmcMessageExt.directionOfRoad2, tmcMessageExt.startLocation, tmcMessageExt.endLocation, tmcMessageExt.eventText, tmcMessageExt.iconListId, tmcMessageExt.onRoute, tmcMessageExt.eventAverageSpeed, tmcMessageExt.eventDuration, tmcMessageExt.isBidirectional, tmcMessageExt.hasGeoPos, tmcMessageExt.geoPosLongitude, tmcMessageExt.geoPosLatitude, tmcMessageExt.eventDelay, tmcMessageExt.distanceToEvent, tmcMessageExt.messageCount, tmcMessageExt.versionInfo, tmcMessageExt.attentionPoint1, tmcMessageExt.attentionPoint2, tmcMessageExt.providerName, tmcMessageExt.timeStamp, tmcMessageExt.roadName, tmcMessageExt.isArea, tmcMessageExt.shouldBeAnnounced, tmcMessageExt.roadNumber, tmcMessageExt.urbanFlag, tmcMessageExt.reserved, tmcMessageExt.locationID, tmcMessageExt.urgent, tmcMessageExt.countryCodeTMC, tmcMessageExt.roadClass, tmcMessageExt.eventCode, tmcMessageExt.rawData, tmcMessageExt.affectedRoadLength);
    }

    public short getComponentType() {
        return 45;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(final DataInputStream dataInputStream) throws IOException {
        super.messageID = dataInputStream.readLong();
        super.streetSignId = dataInputStream.readLong();
        try {
            super.directionOfRoad1 = dataInputStream.readUTF();
        }
        catch (final Exception ex) {
            super.directionOfRoad1 = "Invalid String";
        }
        try {
            super.directionOfRoad2 = dataInputStream.readUTF();
        }
        catch (final Exception ex2) {
            super.directionOfRoad2 = "Invalid String";
        }
        try {
            super.startLocation = dataInputStream.readUTF();
        }
        catch (final Exception ex3) {
            super.startLocation = "Invalid String";
        }
        try {
            super.endLocation = dataInputStream.readUTF();
        }
        catch (final Exception ex4) {
            super.endLocation = "Invalid String";
        }
        final int int1 = dataInputStream.readInt();
        super.eventText = new String[int1];
        if (0 < int1) {
            for (int i = 0; i < int1; ++i) {
                try {
                    super.eventText[i] = dataInputStream.readUTF();
                }
                catch (final Exception ex5) {
                    super.eventText[i] = "Invalid String";
                }
            }
        }
        final int int2 = dataInputStream.readInt();
        super.iconListId = new int[int2];
        if (0 < int2) {
            for (int j = 0; j < int2; ++j) {
                super.iconListId[j] = dataInputStream.readInt();
            }
        }
        super.onRoute = dataInputStream.readBoolean();
        super.eventAverageSpeed = dataInputStream.readLong();
        super.eventDuration = dataInputStream.readLong();
        super.isBidirectional = dataInputStream.readBoolean();
        super.hasGeoPos = dataInputStream.readBoolean();
        super.geoPosLongitude = dataInputStream.readLong();
        super.geoPosLatitude = dataInputStream.readLong();
        super.eventDelay = dataInputStream.readLong();
        super.distanceToEvent = dataInputStream.readLong();
        super.messageCount = dataInputStream.readLong();
        super.versionInfo = dataInputStream.readLong();
        super.attentionPoint1 = dataInputStream.readLong();
        super.attentionPoint2 = dataInputStream.readLong();
        try {
            super.providerName = dataInputStream.readUTF();
        }
        catch (final Exception ex6) {
            super.providerName = "Invalid String";
        }
        super.timeStamp = dataInputStream.readLong();
        try {
            super.roadName = dataInputStream.readUTF();
        }
        catch (final Exception ex7) {
            super.roadName = "Invalid String";
        }
        super.isArea = dataInputStream.readBoolean();
        super.shouldBeAnnounced = dataInputStream.readBoolean();
        try {
            super.roadNumber = dataInputStream.readUTF();
        }
        catch (final Exception ex8) {
            super.roadNumber = "Invalid String";
        }
        super.urbanFlag = dataInputStream.readBoolean();
        super.reserved = dataInputStream.readLong();
        super.locationID = dataInputStream.readLong();
        try {
            super.urgent = dataInputStream.readUTF();
        }
        catch (final Exception ex9) {
            super.urgent = "Invalid String";
        }
        super.countryCodeTMC = dataInputStream.readShort();
        try {
            super.roadClass = dataInputStream.readUTF();
        }
        catch (final Exception ex10) {
            super.roadClass = "Invalid String";
        }
        final int int3 = dataInputStream.readInt();
        super.eventCode = new int[int3];
        if (0 < int3) {
            for (int k = 0; k < int3; ++k) {
                super.eventCode[k] = dataInputStream.readInt();
            }
        }
        try {
            super.rawData = dataInputStream.readUTF();
        }
        catch (final Exception ex11) {
            super.rawData = "Invalid String";
        }
        super.affectedRoadLength = dataInputStream.readLong();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(final DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(super.messageID);
        dataOutputStream.writeLong(super.streetSignId);
        if (null != super.directionOfRoad1) {
            dataOutputStream.writeUTF(super.directionOfRoad1);
        }
        else {
            dataOutputStream.writeUTF("");
        }
        if (null != super.directionOfRoad2) {
            dataOutputStream.writeUTF(super.directionOfRoad2);
        }
        else {
            dataOutputStream.writeUTF("");
        }
        if (null != super.startLocation) {
            dataOutputStream.writeUTF(super.startLocation);
        }
        else {
            dataOutputStream.writeUTF("");
        }
        if (null != super.endLocation) {
            dataOutputStream.writeUTF(super.endLocation);
        }
        else {
            dataOutputStream.writeUTF("");
        }
        if (null != super.eventText) {
            dataOutputStream.writeInt(super.eventText.length);
            for (int i = 0; i < super.eventText.length; ++i) {
                dataOutputStream.writeUTF(super.eventText[i]);
            }
        }
        else {
            dataOutputStream.writeInt(0);
        }
        if (null != super.iconListId) {
            dataOutputStream.writeInt(super.iconListId.length);
            for (int j = 0; j < super.iconListId.length; ++j) {
                dataOutputStream.writeInt(super.iconListId[j]);
            }
        }
        else {
            dataOutputStream.writeInt(0);
        }
        dataOutputStream.writeBoolean(super.onRoute);
        dataOutputStream.writeLong(super.eventAverageSpeed);
        dataOutputStream.writeLong(super.eventDuration);
        dataOutputStream.writeBoolean(super.isBidirectional);
        dataOutputStream.writeBoolean(super.hasGeoPos);
        dataOutputStream.writeLong(super.geoPosLongitude);
        dataOutputStream.writeLong(super.geoPosLatitude);
        dataOutputStream.writeLong(super.eventDelay);
        dataOutputStream.writeLong(super.distanceToEvent);
        dataOutputStream.writeLong(super.messageCount);
        dataOutputStream.writeLong(super.versionInfo);
        dataOutputStream.writeLong(super.attentionPoint1);
        dataOutputStream.writeLong(super.attentionPoint2);
        if (null != super.providerName) {
            dataOutputStream.writeUTF(super.providerName);
        }
        else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeLong(super.timeStamp);
        if (null != super.roadName) {
            dataOutputStream.writeUTF(super.roadName);
        }
        else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeBoolean(super.isArea);
        dataOutputStream.writeBoolean(super.shouldBeAnnounced);
        if (null != super.roadNumber) {
            dataOutputStream.writeUTF(super.roadNumber);
        }
        else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeBoolean(super.urbanFlag);
        dataOutputStream.writeLong(super.reserved);
        dataOutputStream.writeLong(super.locationID);
        if (null != super.urgent) {
            dataOutputStream.writeUTF(super.urgent);
        }
        else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeShort(super.countryCodeTMC);
        if (null != super.roadClass) {
            dataOutputStream.writeUTF(super.roadClass);
        }
        else {
            dataOutputStream.writeUTF("");
        }
        if (null != super.eventCode) {
            dataOutputStream.writeInt(super.eventCode.length);
            for (int k = 0; k < super.eventCode.length; ++k) {
                dataOutputStream.writeInt(super.eventCode[k]);
            }
        }
        else {
            dataOutputStream.writeInt(0);
        }
        if (null != super.rawData) {
            dataOutputStream.writeUTF(super.rawData);
        }
        else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeLong(super.affectedRoadLength);
        return true;
    }
}

