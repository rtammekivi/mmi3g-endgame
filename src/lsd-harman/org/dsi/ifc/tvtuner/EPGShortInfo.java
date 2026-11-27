/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tvtuner;

import java.io.StringWriter;
import org.dsi.ifc.tvtuner.EPGShortProgramInfo;

public class EPGShortInfo {
    public long id;
    public int tvtype;
    public String stationName;
    public EPGShortProgramInfo NowProgramInfo;
    public EPGShortProgramInfo NextProgramInfo;

    public EPGShortInfo() {
        this.id = 0L;
        this.tvtype = 0;
        this.stationName = null;
        this.NowProgramInfo = null;
        this.NextProgramInfo = null;
    }

    public EPGShortInfo(long l, int n, String string, EPGShortProgramInfo ePGShortProgramInfo, EPGShortProgramInfo ePGShortProgramInfo2) {
        this.id = l;
        this.tvtype = n;
        this.stationName = string;
        this.NowProgramInfo = ePGShortProgramInfo;
        this.NextProgramInfo = ePGShortProgramInfo2;
    }

    public long getId() {
        return this.id;
    }

    public int getTvtype() {
        return this.tvtype;
    }

    public String getStationName() {
        return this.stationName;
    }

    public EPGShortProgramInfo getNowProgramInfo() {
        return this.NowProgramInfo;
    }

    public EPGShortProgramInfo getNextProgramInfo() {
        return this.NextProgramInfo;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("EPGShortInfo(");
        stringWriter.write(String.valueOf(this.id));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.tvtype));
        stringWriter.write(",");
        stringWriter.write(this.stationName);
        stringWriter.write(",");
        stringWriter.write(null != this.NowProgramInfo ? this.NowProgramInfo.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(null != this.NextProgramInfo ? this.NextProgramInfo.toString() : "<null>");
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

