/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import java.io.StringWriter;

public class SeatmemoryCapabilities {
    public int seatmemoryFront;
    public int seatmemoryRear;
    public int comfortSideView;
    public int couchPosition;
    public int seatSymmetry;
    public int coDriverSeatSwitcher;
    public int seatmemoryRearLeft;
    public int seatmemoryRearRight;

    public SeatmemoryCapabilities() {
        this.seatmemoryFront = 0;
        this.seatmemoryRear = 0;
        this.comfortSideView = 0;
        this.couchPosition = 0;
        this.seatSymmetry = 0;
        this.coDriverSeatSwitcher = 0;
        this.seatmemoryRearLeft = 0;
        this.seatmemoryRearRight = 0;
    }

    public SeatmemoryCapabilities(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8) {
        this.seatmemoryFront = n;
        this.seatmemoryRear = n2;
        this.comfortSideView = n3;
        this.couchPosition = n4;
        this.seatSymmetry = n5;
        this.coDriverSeatSwitcher = n6;
        this.seatmemoryRearLeft = n7;
        this.seatmemoryRearRight = n8;
    }

    public int getSeatmemoryFront() {
        return this.seatmemoryFront;
    }

    public int getSeatmemoryRear() {
        return this.seatmemoryRear;
    }

    public int getComfortSideView() {
        return this.comfortSideView;
    }

    public int getCouchPosition() {
        return this.couchPosition;
    }

    public int getSeatSymmetry() {
        return this.seatSymmetry;
    }

    public int getCoDriverSeatSwitcher() {
        return this.coDriverSeatSwitcher;
    }

    public int getSeatmemoryRearLeft() {
        return this.seatmemoryRearLeft;
    }

    public int getSeatmemoryRearRight() {
        return this.seatmemoryRearRight;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SeatmemoryCapabilities(");
        stringWriter.write(String.valueOf(this.seatmemoryFront));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.seatmemoryRear));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.comfortSideView));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.couchPosition));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.seatSymmetry));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.coDriverSeatSwitcher));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.seatmemoryRearLeft));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.seatmemoryRearRight));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

