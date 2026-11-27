/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tvtuner;

import java.io.StringWriter;
import org.dsi.ifc.tvtuner.EPGFullProgramInfo;

public class EPGFullInfo {
    public long id;
    public int tvtype;
    public EPGFullProgramInfo NowProgramInfo;
    public EPGFullProgramInfo NextProgramInfo;

    public EPGFullInfo() {
        this.id = 0L;
        this.tvtype = 0;
        this.NowProgramInfo = null;
        this.NextProgramInfo = null;
    }

    public EPGFullInfo(long l, int n, EPGFullProgramInfo ePGFullProgramInfo, EPGFullProgramInfo ePGFullProgramInfo2) {
        this.id = l;
        this.tvtype = n;
        this.NowProgramInfo = ePGFullProgramInfo;
        this.NextProgramInfo = ePGFullProgramInfo2;
    }

    public long getId() {
        return this.id;
    }

    public int getTvtype() {
        return this.tvtype;
    }

    public EPGFullProgramInfo getNowProgramInfo() {
        return this.NowProgramInfo;
    }

    public EPGFullProgramInfo getNextProgramInfo() {
        return this.NextProgramInfo;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("EPGFullInfo(");
        stringWriter.write(String.valueOf(this.id));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.tvtype));
        stringWriter.write(",");
        stringWriter.write(null != this.NowProgramInfo ? this.NowProgramInfo.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(null != this.NextProgramInfo ? this.NextProgramInfo.toString() : "<null>");
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

