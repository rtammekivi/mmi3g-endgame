/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class CallInformation {
    public short telCallID;
    public int telCallState;
    public int telMpty;
    public String telRemName;
    public String telRemNumber;
    public short telNumType;
    public int telCallType;

    public CallInformation() {
        this.telCallID = 0;
        this.telCallState = 0;
        this.telMpty = 0;
        this.telRemName = null;
        this.telRemNumber = null;
        this.telNumType = 0;
        this.telCallType = 0;
    }

    public CallInformation(short s, int n, int n2, String string, String string2, short s2, int n3) {
        this.telCallID = s;
        this.telCallState = n;
        this.telMpty = n2;
        this.telRemName = string;
        this.telRemNumber = string2;
        this.telNumType = s2;
        this.telCallType = n3;
    }

    public short getTelCallID() {
        return this.telCallID;
    }

    public int getTelCallState() {
        return this.telCallState;
    }

    public int getTelMpty() {
        return this.telMpty;
    }

    public String getTelRemName() {
        return this.telRemName;
    }

    public String getTelRemNumber() {
        return this.telRemNumber;
    }

    public short getTelNumType() {
        return this.telNumType;
    }

    public int getTelCallType() {
        return this.telCallType;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CallInformation(");
        stringWriter.write(String.valueOf(this.telCallID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telCallState));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telMpty));
        stringWriter.write(",");
        stringWriter.write(this.telRemName);
        stringWriter.write(",");
        stringWriter.write(this.telRemNumber);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telNumType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telCallType));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

