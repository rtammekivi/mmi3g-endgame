/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.sysapp;

public class SystemStateInfo {
    public int stateId;
    public int stateValue;

    public SystemStateInfo() {
        this.stateId = -1;
        this.stateValue = -1;
    }

    public SystemStateInfo(int n, int n2) {
        this.stateId = n;
        this.stateValue = n2;
    }

    public int getStateId() {
        return this.stateId;
    }

    public void setStateId(int n) {
        this.stateId = n;
    }

    public int getStateValue() {
        return this.stateValue;
    }

    public void setStateValue(int n) {
        this.stateValue = n;
    }

    public String toString() {
        return "SystemStateInfo(" + String.valueOf(this.stateId) + "," + String.valueOf(this.stateValue) + ")";
    }
}

