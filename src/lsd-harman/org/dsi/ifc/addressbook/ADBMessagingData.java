/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.addressbook;

import java.io.StringWriter;

public class ADBMessagingData {
    public long messageID;
    public long messageType;
    public String email;
    public String url;

    public ADBMessagingData() {
        this.messageID = 0L;
        this.messageType = 0L;
        this.email = null;
        this.url = null;
    }

    public ADBMessagingData(long l, long l2, String string, String string2) {
        this.messageID = l;
        this.messageType = l2;
        this.email = string;
        this.url = string2;
    }

    public long getMessageID() {
        return this.messageID;
    }

    public long getMessageType() {
        return this.messageType;
    }

    public String getEmail() {
        return this.email;
    }

    public String getUrl() {
        return this.url;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ADBMessagingData(");
        stringWriter.write(String.valueOf(this.messageID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.messageType));
        stringWriter.write(",");
        stringWriter.write(this.email);
        stringWriter.write(",");
        stringWriter.write(this.url);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

