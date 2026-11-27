/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import java.io.StringWriter;

public class DoorLockingComfort {
    public boolean frontDoors;
    public boolean rearDoors;

    public DoorLockingComfort() {
        this.frontDoors = false;
        this.rearDoors = false;
    }

    public DoorLockingComfort(boolean bl, boolean bl2) {
        this.frontDoors = bl;
        this.rearDoors = bl2;
    }

    public boolean isFrontDoors() {
        return this.frontDoors;
    }

    public boolean isRearDoors() {
        return this.rearDoors;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DoorLockingComfort(");
        stringWriter.write(String.valueOf(this.frontDoors));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rearDoors));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

