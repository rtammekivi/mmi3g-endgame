/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class CallDuration {
    public short telCallID;
    public int telElapsedTime;

    public CallDuration() {
        this.telCallID = 0;
        this.telElapsedTime = 0;
    }

    public CallDuration(short s, int n) {
        this.telCallID = s;
        this.telElapsedTime = n;
    }

    public short getTelCallID() {
        return this.telCallID;
    }

    public int getTelElapsedTime() {
        return this.telElapsedTime;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CallDuration(");
        stringWriter.write(String.valueOf(this.telCallID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telElapsedTime));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

