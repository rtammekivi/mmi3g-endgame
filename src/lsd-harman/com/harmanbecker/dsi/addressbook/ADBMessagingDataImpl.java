/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.addressbook;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.addressbook.ADBMessagingData;

public final class ADBMessagingDataImpl
extends ADBMessagingData
implements DSIStreamElement {
    public ADBMessagingDataImpl() {
    }

    public ADBMessagingDataImpl(long l, long l2, String string, String string2) {
        super(l, l2, string, string2);
    }

    public ADBMessagingDataImpl(ADBMessagingData aDBMessagingData) {
        super(aDBMessagingData.messageID, aDBMessagingData.messageType, aDBMessagingData.email, aDBMessagingData.url);
    }

    public short getComponentType() {
        return 23;
    }

    public short getElementType() {
        return 13;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.messageID = dataInputStream.readLong();
        this.messageType = dataInputStream.readLong();
        try {
            this.email = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.email = "Invalid String";
        }
        try {
            this.url = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.url = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.messageID);
        dataOutputStream.writeLong(this.messageType);
        if (null != this.email) {
            dataOutputStream.writeUTF(this.email);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.url) {
            dataOutputStream.writeUTF(this.url);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

