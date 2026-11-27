/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class LockStateStruct {
    public int telLockState;
    public int telRetryCounter;

    public LockStateStruct() {
        this.telLockState = 0;
        this.telRetryCounter = 0;
    }

    public LockStateStruct(int n, int n2) {
        this.telLockState = n;
        this.telRetryCounter = n2;
    }

    public int getTelLockState() {
        return this.telLockState;
    }

    public int getTelRetryCounter() {
        return this.telRetryCounter;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("LockStateStruct(");
        stringWriter.write(String.valueOf(this.telLockState));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telRetryCounter));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

