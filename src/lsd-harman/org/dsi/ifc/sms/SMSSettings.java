/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sms;

import java.io.StringWriter;

public class SMSSettings {
    public short validity;
    public int deliveryReport;
    public int storeSMOnSend;

    public SMSSettings() {
        this.validity = 0;
        this.deliveryReport = 0;
        this.storeSMOnSend = 0;
    }

    public SMSSettings(short s, int n, int n2) {
        this.validity = s;
        this.deliveryReport = n;
        this.storeSMOnSend = n2;
    }

    public short getValidity() {
        return this.validity;
    }

    public int getDeliveryReport() {
        return this.deliveryReport;
    }

    public int getStoreSMOnSend() {
        return this.storeSMOnSend;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SMSSettings(");
        stringWriter.write(String.valueOf(this.validity));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.deliveryReport));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.storeSMOnSend));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

