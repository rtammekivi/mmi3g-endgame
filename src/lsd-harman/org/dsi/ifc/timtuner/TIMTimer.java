/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.timtuner;

import java.io.StringWriter;

public class TIMTimer {
    public short timerID;
    public short timerMinutes;
    public short timerHour;
    public boolean timerActive;

    public TIMTimer() {
        this.timerID = 0;
        this.timerMinutes = 0;
        this.timerHour = 0;
        this.timerActive = false;
    }

    public TIMTimer(short s, short s2, short s3, boolean bl) {
        this.timerID = s;
        this.timerMinutes = s2;
        this.timerHour = s3;
        this.timerActive = bl;
    }

    public short getTimerID() {
        return this.timerID;
    }

    public short getTimerMinutes() {
        return this.timerMinutes;
    }

    public short getTimerHour() {
        return this.timerHour;
    }

    public boolean isTimerActive() {
        return this.timerActive;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("TIMTimer(");
        stringWriter.write(String.valueOf(this.timerID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.timerMinutes));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.timerHour));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.timerActive));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

