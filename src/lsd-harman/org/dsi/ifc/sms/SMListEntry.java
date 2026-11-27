/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sms;

import java.io.StringWriter;
import org.dsi.ifc.sms.SMDateTime;

public class SMListEntry {
    public long identifier;
    public int location;
    public String phoneNumber;
    public String matchedName;
    public int type;
    public int status;
    public SMDateTime dateTime;
    public short reference;
    public short concatNrMsgs;
    public short concatIndex;

    public SMListEntry() {
        this.identifier = 0L;
        this.location = 0;
        this.phoneNumber = null;
        this.matchedName = null;
        this.type = 0;
        this.status = 0;
        this.dateTime = null;
        this.reference = 0;
        this.concatNrMsgs = 0;
        this.concatIndex = 0;
    }

    public SMListEntry(long l, int n, String string, String string2, int n2, int n3, SMDateTime sMDateTime, short s, short s2, short s3) {
        this.identifier = l;
        this.location = n;
        this.phoneNumber = string;
        this.matchedName = string2;
        this.type = n2;
        this.status = n3;
        this.dateTime = sMDateTime;
        this.reference = s;
        this.concatNrMsgs = s2;
        this.concatIndex = s3;
    }

    public long getIdentifier() {
        return this.identifier;
    }

    public int getLocation() {
        return this.location;
    }

    public String getPhoneNumber() {
        return this.phoneNumber;
    }

    public String getMatchedName() {
        return this.matchedName;
    }

    public int getType() {
        return this.type;
    }

    public int getStatus() {
        return this.status;
    }

    public SMDateTime getDateTime() {
        return this.dateTime;
    }

    public short getReference() {
        return this.reference;
    }

    public short getConcatNrMsgs() {
        return this.concatNrMsgs;
    }

    public short getConcatIndex() {
        return this.concatIndex;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SMListEntry(");
        stringWriter.write(String.valueOf(this.identifier));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.location));
        stringWriter.write(",");
        stringWriter.write(this.phoneNumber);
        stringWriter.write(",");
        stringWriter.write(this.matchedName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.type));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.status));
        stringWriter.write(",");
        stringWriter.write(null != this.dateTime ? this.dateTime.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.reference));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.concatNrMsgs));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.concatIndex));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

