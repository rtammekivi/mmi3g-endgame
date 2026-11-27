/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.addressbook;

import java.io.StringWriter;

public class ADBPhoneData {
    public long phoneID;
    public String number;
    public long type;

    public ADBPhoneData() {
        this.phoneID = 0L;
        this.number = null;
        this.type = 0L;
    }

    public ADBPhoneData(long l, String string, long l2) {
        this.phoneID = l;
        this.number = string;
        this.type = l2;
    }

    public long getPhoneID() {
        return this.phoneID;
    }

    public String getNumber() {
        return this.number;
    }

    public long getType() {
        return this.type;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ADBPhoneData(");
        stringWriter.write(String.valueOf(this.phoneID));
        stringWriter.write(",");
        stringWriter.write(this.number);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.type));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

