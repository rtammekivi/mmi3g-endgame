/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tvtuner;

import java.io.StringWriter;
import org.dsi.ifc.tvtuner.ServiceInfo;
import org.dsi.ifc.tvtuner.Time;

public class ProgramInfo {
    public ServiceInfo serviceInfo;
    public String channelName;
    public int videoFormat;
    public short availableAudioFormat;
    public int selectedAudioFormat;
    public int epgFlag;
    public int ttFlag;
    public int databroadcastFlag1;
    public int databroadcastFlag2;
    public int databroadcastFlag3;
    public int announcement;
    public int payTVMode;
    public int casInfo;
    public int contentGroup;
    public short contentDetail;
    public short parentalRating;
    public Time nowStartTime;
    public Time nowEndTime;
    public String epgQuickInfo;

    public ProgramInfo() {
        this.serviceInfo = null;
        this.channelName = null;
        this.videoFormat = 0;
        this.availableAudioFormat = 0;
        this.selectedAudioFormat = 0;
        this.epgFlag = 0;
        this.ttFlag = 0;
        this.databroadcastFlag1 = 0;
        this.databroadcastFlag2 = 0;
        this.databroadcastFlag3 = 0;
        this.announcement = 0;
        this.payTVMode = 0;
        this.casInfo = 0;
        this.contentGroup = 0;
        this.contentDetail = 0;
        this.parentalRating = 0;
        this.nowStartTime = null;
        this.nowEndTime = null;
        this.epgQuickInfo = null;
    }

    public ProgramInfo(ServiceInfo serviceInfo, String string, int n, short s, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, short s2, short s3, Time time, Time time2, String string2) {
        this.serviceInfo = serviceInfo;
        this.channelName = string;
        this.videoFormat = n;
        this.availableAudioFormat = s;
        this.selectedAudioFormat = n2;
        this.epgFlag = n3;
        this.ttFlag = n4;
        this.databroadcastFlag1 = n5;
        this.databroadcastFlag2 = n6;
        this.databroadcastFlag3 = n7;
        this.announcement = n8;
        this.payTVMode = n9;
        this.casInfo = n10;
        this.contentGroup = n11;
        this.contentDetail = s2;
        this.parentalRating = s3;
        this.nowStartTime = time;
        this.nowEndTime = time2;
        this.epgQuickInfo = string2;
    }

    public ServiceInfo getServiceInfo() {
        return this.serviceInfo;
    }

    public String getChannelName() {
        return this.channelName;
    }

    public int getVideoFormat() {
        return this.videoFormat;
    }

    public short getAvailableAudioFormat() {
        return this.availableAudioFormat;
    }

    public int getSelectedAudioFormat() {
        return this.selectedAudioFormat;
    }

    public int getEpgFlag() {
        return this.epgFlag;
    }

    public int getTtFlag() {
        return this.ttFlag;
    }

    public int getDatabroadcastFlag1() {
        return this.databroadcastFlag1;
    }

    public int getDatabroadcastFlag2() {
        return this.databroadcastFlag2;
    }

    public int getDatabroadcastFlag3() {
        return this.databroadcastFlag3;
    }

    public int getAnnouncement() {
        return this.announcement;
    }

    public int getPayTVMode() {
        return this.payTVMode;
    }

    public int getCasInfo() {
        return this.casInfo;
    }

    public int getContentGroup() {
        return this.contentGroup;
    }

    public short getContentDetail() {
        return this.contentDetail;
    }

    public short getParentalRating() {
        return this.parentalRating;
    }

    public Time getNowStartTime() {
        return this.nowStartTime;
    }

    public Time getNowEndTime() {
        return this.nowEndTime;
    }

    public String getEpgQuickInfo() {
        return this.epgQuickInfo;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ProgramInfo(");
        stringWriter.write(null != this.serviceInfo ? this.serviceInfo.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(this.channelName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.videoFormat));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.availableAudioFormat));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.selectedAudioFormat));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.epgFlag));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ttFlag));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.databroadcastFlag1));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.databroadcastFlag2));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.databroadcastFlag3));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.announcement));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.payTVMode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.casInfo));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.contentGroup));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.contentDetail));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.parentalRating));
        stringWriter.write(",");
        stringWriter.write(null != this.nowStartTime ? this.nowStartTime.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(null != this.nowEndTime ? this.nowEndTime.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(this.epgQuickInfo);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

