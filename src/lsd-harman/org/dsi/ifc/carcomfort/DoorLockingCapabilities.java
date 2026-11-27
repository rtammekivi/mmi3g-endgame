/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import java.io.StringWriter;

public class DoorLockingCapabilities {
    public int numberOfDoors;
    public int numberOfWindows;
    public int heckRollo;
    public int heckLock;
    public int autoLock;
    public int mirrorProtection;
    public int theftWarning;
    public int comfortOpenFront;
    public int comfortOpenRear;
    public int comfortOpenSunRoof;
    public int doorlockingRearDoorLeft;
    public int doorlockingRearDoorRight;
    public int doorlockingOneDoor;
    public int doorlockingCoDriver;

    public DoorLockingCapabilities() {
        this.numberOfDoors = 0;
        this.numberOfWindows = 0;
        this.heckRollo = 0;
        this.heckLock = 0;
        this.autoLock = 0;
        this.mirrorProtection = 0;
        this.theftWarning = 0;
        this.comfortOpenFront = 0;
        this.comfortOpenRear = 0;
        this.comfortOpenSunRoof = 0;
        this.doorlockingRearDoorLeft = 0;
        this.doorlockingRearDoorRight = 0;
        this.doorlockingOneDoor = 0;
        this.doorlockingCoDriver = 0;
    }

    public DoorLockingCapabilities(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, int n12, int n13, int n14) {
        this.numberOfDoors = n;
        this.numberOfWindows = n2;
        this.heckRollo = n3;
        this.heckLock = n4;
        this.autoLock = n5;
        this.mirrorProtection = n6;
        this.theftWarning = n7;
        this.comfortOpenFront = n8;
        this.comfortOpenRear = n9;
        this.comfortOpenSunRoof = n10;
        this.doorlockingRearDoorLeft = n11;
        this.doorlockingRearDoorRight = n12;
        this.doorlockingOneDoor = n13;
        this.doorlockingCoDriver = n14;
    }

    public int getNumberOfDoors() {
        return this.numberOfDoors;
    }

    public int getNumberOfWindows() {
        return this.numberOfWindows;
    }

    public int getHeckRollo() {
        return this.heckRollo;
    }

    public int getHeckLock() {
        return this.heckLock;
    }

    public int getAutoLock() {
        return this.autoLock;
    }

    public int getMirrorProtection() {
        return this.mirrorProtection;
    }

    public int getTheftWarning() {
        return this.theftWarning;
    }

    public int getComfortOpenFront() {
        return this.comfortOpenFront;
    }

    public int getComfortOpenRear() {
        return this.comfortOpenRear;
    }

    public int getComfortOpenSunRoof() {
        return this.comfortOpenSunRoof;
    }

    public int getDoorlockingRearDoorLeft() {
        return this.doorlockingRearDoorLeft;
    }

    public int getDoorlockingRearDoorRight() {
        return this.doorlockingRearDoorRight;
    }

    public int getDoorlockingOneDoor() {
        return this.doorlockingOneDoor;
    }

    public int getDoorlockingCoDriver() {
        return this.doorlockingCoDriver;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DoorLockingCapabilities(");
        stringWriter.write(String.valueOf(this.numberOfDoors));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.numberOfWindows));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.heckRollo));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.heckLock));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.autoLock));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.mirrorProtection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.theftWarning));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.comfortOpenFront));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.comfortOpenRear));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.comfortOpenSunRoof));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.doorlockingRearDoorLeft));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.doorlockingRearDoorRight));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.doorlockingOneDoor));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.doorlockingCoDriver));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

