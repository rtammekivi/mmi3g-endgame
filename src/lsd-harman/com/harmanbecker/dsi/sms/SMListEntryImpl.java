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
import org.dsi.ifc.sms.SMListEntry;

public final class SMListEntryImpl
extends SMListEntry
implements DSIStreamElement {
    public SMListEntryImpl() {
    }

    public SMListEntryImpl(long l, int n, String string, String string2, int n2, int n3, SMDateTime sMDateTime, short s, short s2, short s3) {
        super(l, n, string, string2, n2, n3, sMDateTime, s, s2, s3);
    }

    public SMListEntryImpl(SMListEntry sMListEntry) {
        super(sMListEntry.identifier, sMListEntry.location, sMListEntry.phoneNumber, sMListEntry.matchedName, sMListEntry.type, sMListEntry.status, sMListEntry.dateTime, sMListEntry.reference, sMListEntry.concatNrMsgs, sMListEntry.concatIndex);
    }

    public short getComponentType() {
        return 25;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.identifier = dataInputStream.readLong();
        this.location = dataInputStream.readInt();
        try {
            this.phoneNumber = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.phoneNumber = "Invalid String";
        }
        try {
            this.matchedName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.matchedName = "Invalid String";
        }
        this.type = dataInputStream.readInt();
        this.status = dataInputStream.readInt();
        SMDateTimeImpl sMDateTimeImpl = new SMDateTimeImpl();
        sMDateTimeImpl.decodePayload(dataInputStream);
        this.dateTime = sMDateTimeImpl;
        this.reference = dataInputStream.readShort();
        this.concatNrMsgs = dataInputStream.readShort();
        this.concatIndex = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.identifier);
        dataOutputStream.writeInt(this.location);
        if (null != this.phoneNumber) {
            dataOutputStream.writeUTF(this.phoneNumber);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.matchedName) {
            dataOutputStream.writeUTF(this.matchedName);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.type);
        dataOutputStream.writeInt(this.status);
        if (null != this.dateTime) {
            SMDateTimeImpl sMDateTimeImpl = new SMDateTimeImpl(this.dateTime);
            sMDateTimeImpl.encodePayload(dataOutputStream);
        } else {
            SMDateTimeImpl sMDateTimeImpl = new SMDateTimeImpl(this.dateTime);
            sMDateTimeImpl.encodePayload(dataOutputStream);
        }
        dataOutputStream.writeShort(this.reference);
        dataOutputStream.writeShort(this.concatNrMsgs);
        dataOutputStream.writeShort(this.concatIndex);
        return true;
    }
}

