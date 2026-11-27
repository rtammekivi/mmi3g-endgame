/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import java.io.StringWriter;

public class DoorLockingFunctionality {
    public boolean coDriverDoor;
    public boolean doorRearLeft;
    public boolean doorRearRight;
    public boolean oneDoor;

    public DoorLockingFunctionality() {
        this.coDriverDoor = false;
        this.doorRearLeft = false;
        this.doorRearRight = false;
        this.oneDoor = false;
    }

    public DoorLockingFunctionality(boolean bl, boolean bl2, boolean bl3, boolean bl4) {
        this.coDriverDoor = bl;
        this.doorRearLeft = bl2;
        this.doorRearRight = bl3;
        this.oneDoor = bl4;
    }

    public boolean isCoDriverDoor() {
        return this.coDriverDoor;
    }

    public boolean isDoorRearLeft() {
        return this.doorRearLeft;
    }

    public boolean isDoorRearRight() {
        return this.doorRearRight;
    }

    public boolean isOneDoor() {
        return this.oneDoor;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DoorLockingFunctionality(");
        stringWriter.write(String.valueOf(this.coDriverDoor));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.doorRearLeft));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.doorRearRight));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.oneDoor));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

