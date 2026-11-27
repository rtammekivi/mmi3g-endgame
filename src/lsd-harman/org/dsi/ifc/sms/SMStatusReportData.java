/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sms;

import java.io.StringWriter;
import org.dsi.ifc.sms.SMDateTime;

public class SMStatusReportData {
    public int location;
    public String destinationNumber;
    public String matchedName;
    public int messageStatus;
    public int deliveryStatus;
    public SMDateTime sendDateTime;
    public SMDateTime deliverDateTime;

    public SMStatusReportData() {
        this.location = 0;
        this.destinationNumber = null;
        this.matchedName = null;
        this.messageStatus = 0;
        this.deliveryStatus = 0;
        this.sendDateTime = null;
        this.deliverDateTime = null;
    }

    public SMStatusReportData(int n, String string, String string2, int n2, int n3, SMDateTime sMDateTime, SMDateTime sMDateTime2) {
        this.location = n;
        this.destinationNumber = string;
        this.matchedName = string2;
        this.messageStatus = n2;
        this.deliveryStatus = n3;
        this.sendDateTime = sMDateTime;
        this.deliverDateTime = sMDateTime2;
    }

    public int getLocation() {
        return this.location;
    }

    public String getDestinationNumber() {
        return this.destinationNumber;
    }

    public String getMatchedName() {
        return this.matchedName;
    }

    public int getMessageStatus() {
        return this.messageStatus;
    }

    public int getDeliveryStatus() {
        return this.deliveryStatus;
    }

    public SMDateTime getSendDateTime() {
        return this.sendDateTime;
    }

    public SMDateTime getDeliverDateTime() {
        return this.deliverDateTime;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SMStatusReportData(");
        stringWriter.write(String.valueOf(this.location));
        stringWriter.write(",");
        stringWriter.write(this.destinationNumber);
        stringWriter.write(",");
        stringWriter.write(this.matchedName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.messageStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.deliveryStatus));
        stringWriter.write(",");
        stringWriter.write(null != this.sendDateTime ? this.sendDateTime.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(null != this.deliverDateTime ? this.deliverDateTime.toString() : "<null>");
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

