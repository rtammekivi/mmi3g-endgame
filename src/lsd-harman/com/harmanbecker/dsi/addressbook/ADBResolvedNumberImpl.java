/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.addressbook;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.addressbook.ADBResolvedNumber;

public final class ADBResolvedNumberImpl
extends ADBResolvedNumber
implements DSIStreamElement {
    public ADBResolvedNumberImpl() {
    }

    public ADBResolvedNumberImpl(long l, long l2, String string, int n, String string2, long l3) {
        super(l, l2, string, n, string2, l3);
    }

    public ADBResolvedNumberImpl(ADBResolvedNumber aDBResolvedNumber) {
        super(aDBResolvedNumber.entryID, aDBResolvedNumber.entryType, aDBResolvedNumber.generalDescription, aDBResolvedNumber.voiceTagID, aDBResolvedNumber.number, aDBResolvedNumber.type);
    }

    public short getComponentType() {
        return 23;
    }

    public short getElementType() {
        return 14;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.entryID = dataInputStream.readLong();
        this.entryType = dataInputStream.readLong();
        try {
            this.generalDescription = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.generalDescription = "Invalid String";
        }
        this.voiceTagID = dataInputStream.readInt();
        try {
            this.number = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.number = "Invalid String";
        }
        this.type = dataInputStream.readLong();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.entryID);
        dataOutputStream.writeLong(this.entryType);
        if (null != this.generalDescription) {
            dataOutputStream.writeUTF(this.generalDescription);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.voiceTagID);
        if (null != this.number) {
            dataOutputStream.writeUTF(this.number);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeLong(this.type);
        return true;
    }
}

