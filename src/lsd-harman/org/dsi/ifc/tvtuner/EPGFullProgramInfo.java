/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tvtuner;

import java.io.StringWriter;
import org.dsi.ifc.tvtuner.EPGShortProgramInfo;

public class EPGFullProgramInfo {
    public EPGShortProgramInfo shortInfo;
    public int contentGroup;
    public short contentDetail;
    public short parentalRating;
    public int payTVMode;
    public String epgPage1;
    public String epgPage2;
    public String epgPage3;
    public String epgPage4;

    public EPGFullProgramInfo() {
        this.shortInfo = null;
        this.contentGroup = 0;
        this.contentDetail = 0;
        this.parentalRating = 0;
        this.payTVMode = 0;
        this.epgPage1 = null;
        this.epgPage2 = null;
        this.epgPage3 = null;
        this.epgPage4 = null;
    }

    public EPGFullProgramInfo(EPGShortProgramInfo ePGShortProgramInfo, int n, short s, short s2, int n2, String string, String string2, String string3, String string4) {
        this.shortInfo = ePGShortProgramInfo;
        this.contentGroup = n;
        this.contentDetail = s;
        this.parentalRating = s2;
        this.payTVMode = n2;
        this.epgPage1 = string;
        this.epgPage2 = string2;
        this.epgPage3 = string3;
        this.epgPage4 = string4;
    }

    public EPGShortProgramInfo getShortInfo() {
        return this.shortInfo;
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

    public int getPayTVMode() {
        return this.payTVMode;
    }

    public String getEpgPage1() {
        return this.epgPage1;
    }

    public String getEpgPage2() {
        return this.epgPage2;
    }

    public String getEpgPage3() {
        return this.epgPage3;
    }

    public String getEpgPage4() {
        return this.epgPage4;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("EPGFullProgramInfo(");
        stringWriter.write(null != this.shortInfo ? this.shortInfo.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.contentGroup));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.contentDetail));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.parentalRating));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.payTVMode));
        stringWriter.write(",");
        stringWriter.write(this.epgPage1);
        stringWriter.write(",");
        stringWriter.write(this.epgPage2);
        stringWriter.write(",");
        stringWriter.write(this.epgPage3);
        stringWriter.write(",");
        stringWriter.write(this.epgPage4);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

