/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tvtuner;

import java.io.StringWriter;
import org.dsi.ifc.tvtuner.Time;

public class EPGShortProgramInfo {
    public String programInfo;
    public Time startTime;
    public Time endTime;

    public EPGShortProgramInfo() {
        this.programInfo = null;
        this.startTime = null;
        this.endTime = null;
    }

    public EPGShortProgramInfo(String string, Time time, Time time2) {
        this.programInfo = string;
        this.startTime = time;
        this.endTime = time2;
    }

    public String getProgramInfo() {
        return this.programInfo;
    }

    public Time getStartTime() {
        return this.startTime;
    }

    public Time getEndTime() {
        return this.endTime;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("EPGShortProgramInfo(");
        stringWriter.write(this.programInfo);
        stringWriter.write(",");
        stringWriter.write(null != this.startTime ? this.startTime.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(null != this.endTime ? this.endTime.toString() : "<null>");
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

