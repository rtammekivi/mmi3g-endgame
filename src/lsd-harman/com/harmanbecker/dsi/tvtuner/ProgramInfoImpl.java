/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tvtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.tvtuner.ServiceInfoImpl;
import com.harmanbecker.dsi.tvtuner.TimeImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.tvtuner.ProgramInfo;
import org.dsi.ifc.tvtuner.ServiceInfo;
import org.dsi.ifc.tvtuner.Time;

public final class ProgramInfoImpl
extends ProgramInfo
implements DSIStreamElement {
    public ProgramInfoImpl() {
    }

    public ProgramInfoImpl(ServiceInfo serviceInfo, String string, int n, short s, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, short s2, short s3, Time time, Time time2, String string2) {
        super(serviceInfo, string, n, s, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, s2, s3, time, time2, string2);
    }

    public ProgramInfoImpl(ProgramInfo programInfo) {
        super(programInfo.serviceInfo, programInfo.channelName, programInfo.videoFormat, programInfo.availableAudioFormat, programInfo.selectedAudioFormat, programInfo.epgFlag, programInfo.ttFlag, programInfo.databroadcastFlag1, programInfo.databroadcastFlag2, programInfo.databroadcastFlag3, programInfo.announcement, programInfo.payTVMode, programInfo.casInfo, programInfo.contentGroup, programInfo.contentDetail, programInfo.parentalRating, programInfo.nowStartTime, programInfo.nowEndTime, programInfo.epgQuickInfo);
    }

    public short getComponentType() {
        return 35;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        ServiceInfoImpl serviceInfoImpl = new ServiceInfoImpl();
        serviceInfoImpl.decodePayload(dataInputStream);
        this.serviceInfo = serviceInfoImpl;
        try {
            this.channelName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.channelName = "Invalid String";
        }
        this.videoFormat = dataInputStream.readInt();
        this.availableAudioFormat = dataInputStream.readShort();
        this.selectedAudioFormat = dataInputStream.readInt();
        this.epgFlag = dataInputStream.readInt();
        this.ttFlag = dataInputStream.readInt();
        this.databroadcastFlag1 = dataInputStream.readInt();
        this.databroadcastFlag2 = dataInputStream.readInt();
        this.databroadcastFlag3 = dataInputStream.readInt();
        this.announcement = dataInputStream.readInt();
        this.payTVMode = dataInputStream.readInt();
        this.casInfo = dataInputStream.readInt();
        this.contentGroup = dataInputStream.readInt();
        this.contentDetail = dataInputStream.readShort();
        this.parentalRating = dataInputStream.readShort();
        TimeImpl timeImpl = new TimeImpl();
        timeImpl.decodePayload(dataInputStream);
        this.nowStartTime = timeImpl;
        TimeImpl timeImpl2 = new TimeImpl();
        timeImpl2.decodePayload(dataInputStream);
        this.nowEndTime = timeImpl2;
        try {
            this.epgQuickInfo = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.epgQuickInfo = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.serviceInfo) {
            ServiceInfoImpl dSIStreamElement;
            (dSIStreamElement = new ServiceInfoImpl(this.serviceInfo)).encodePayload(dataOutputStream);
        } else {
            ServiceInfoImpl dSIStreamElement;
            (dSIStreamElement = new ServiceInfoImpl(this.serviceInfo)).encodePayload(dataOutputStream);
        }
        if (null != this.channelName) {
            dataOutputStream.writeUTF(this.channelName);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.videoFormat);
        dataOutputStream.writeShort(this.availableAudioFormat);
        dataOutputStream.writeInt(this.selectedAudioFormat);
        dataOutputStream.writeInt(this.epgFlag);
        dataOutputStream.writeInt(this.ttFlag);
        dataOutputStream.writeInt(this.databroadcastFlag1);
        dataOutputStream.writeInt(this.databroadcastFlag2);
        dataOutputStream.writeInt(this.databroadcastFlag3);
        dataOutputStream.writeInt(this.announcement);
        dataOutputStream.writeInt(this.payTVMode);
        dataOutputStream.writeInt(this.casInfo);
        dataOutputStream.writeInt(this.contentGroup);
        dataOutputStream.writeShort(this.contentDetail);
        dataOutputStream.writeShort(this.parentalRating);
        if (null != this.nowStartTime) {
            TimeImpl dSIStreamElement;
            (dSIStreamElement = new TimeImpl(this.nowStartTime)).encodePayload(dataOutputStream);
        } else {
            TimeImpl dSIStreamElement;
            (dSIStreamElement = new TimeImpl(this.nowStartTime)).encodePayload(dataOutputStream);
        }
        if (null != this.nowEndTime) {
            TimeImpl dSIStreamElement;
            (dSIStreamElement = new TimeImpl(this.nowEndTime)).encodePayload(dataOutputStream);
        } else {
            TimeImpl dSIStreamElement;
            (dSIStreamElement = new TimeImpl(this.nowEndTime)).encodePayload(dataOutputStream);
        }
        if (null != this.epgQuickInfo) {
            dataOutputStream.writeUTF(this.epgQuickInfo);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

