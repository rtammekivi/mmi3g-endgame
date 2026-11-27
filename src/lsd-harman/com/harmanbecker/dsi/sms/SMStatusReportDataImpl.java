/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sms;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.sms.SMDateTimeImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sms.SMDateTime;
import org.dsi.ifc.sms.SMStatusReportData;

public final class SMStatusReportDataImpl
extends SMStatusReportData
implements DSIStreamElement {
    public SMStatusReportDataImpl() {
    }

    public SMStatusReportDataImpl(int n, String string, String string2, int n2, int n3, SMDateTime sMDateTime, SMDateTime sMDateTime2) {
        super(n, string, string2, n2, n3, sMDateTime, sMDateTime2);
    }

    public SMStatusReportDataImpl(SMStatusReportData sMStatusReportData) {
        super(sMStatusReportData.location, sMStatusReportData.destinationNumber, sMStatusReportData.matchedName, sMStatusReportData.messageStatus, sMStatusReportData.deliveryStatus, sMStatusReportData.sendDateTime, sMStatusReportData.deliverDateTime);
    }

    public short getComponentType() {
        return 25;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.location = dataInputStream.readInt();
        try {
            this.destinationNumber = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.destinationNumber = "Invalid String";
        }
        try {
            this.matchedName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.matchedName = "Invalid String";
        }
        this.messageStatus = dataInputStream.readInt();
        this.deliveryStatus = dataInputStream.readInt();
        SMDateTimeImpl sMDateTimeImpl = new SMDateTimeImpl();
        sMDateTimeImpl.decodePayload(dataInputStream);
        this.sendDateTime = sMDateTimeImpl;
        SMDateTimeImpl sMDateTimeImpl2 = new SMDateTimeImpl();
        sMDateTimeImpl2.decodePayload(dataInputStream);
        this.deliverDateTime = sMDateTimeImpl2;
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        SMDateTimeImpl sMDateTimeImpl;
        dataOutputStream.writeInt(this.location);
        if (null != this.destinationNumber) {
            dataOutputStream.writeUTF(this.destinationNumber);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.matchedName) {
            dataOutputStream.writeUTF(this.matchedName);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.messageStatus);
        dataOutputStream.writeInt(this.deliveryStatus);
        if (null != this.sendDateTime) {
            sMDateTimeImpl = new SMDateTimeImpl(this.sendDateTime);
            sMDateTimeImpl.encodePayload(dataOutputStream);
        } else {
            sMDateTimeImpl = new SMDateTimeImpl(this.sendDateTime);
            sMDateTimeImpl.encodePayload(dataOutputStream);
        }
        if (null != this.deliverDateTime) {
            sMDateTimeImpl = new SMDateTimeImpl(this.deliverDateTime);
            sMDateTimeImpl.encodePayload(dataOutputStream);
        } else {
            sMDateTimeImpl = new SMDateTimeImpl(this.deliverDateTime);
            sMDateTimeImpl.encodePayload(dataOutputStream);
        }
        return true;
    }
}

