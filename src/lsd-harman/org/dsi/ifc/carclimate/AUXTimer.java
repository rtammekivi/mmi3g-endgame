/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import java.io.StringWriter;

public class AUXTimer {
    public int hours;
    public int minutes;
    public int day;
    public int month;
    public int year;

    public AUXTimer() {
        this.hours = 0;
        this.minutes = 0;
        this.day = 0;
        this.month = 0;
        this.year = 0;
    }

    public AUXTimer(int n, int n2, int n3, int n4, int n5) {
        this.hours = n;
        this.minutes = n2;
        this.day = n3;
        this.month = n4;
        this.year = n5;
    }

    public int getHours() {
        return this.hours;
    }

    public int getMinutes() {
        return this.minutes;
    }

    public int getDay() {
        return this.day;
    }

    public int getMonth() {
        return this.month;
    }

    public int getYear() {
        return this.year;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("AUXTimer(");
        stringWriter.write(String.valueOf(this.hours));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.minutes));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.day));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.month));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.year));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

