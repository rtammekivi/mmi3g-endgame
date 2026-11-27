/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.addressbook;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.addressbook.ADBPhoneData;

public final class ADBPhoneDataImpl
extends ADBPhoneData
implements DSIStreamElement {
    public ADBPhoneDataImpl() {
    }

    public ADBPhoneDataImpl(long l, String string, long l2) {
        super(l, string, l2);
    }

    public ADBPhoneDataImpl(ADBPhoneData aDBPhoneData) {
        super(aDBPhoneData.phoneID, aDBPhoneData.number, aDBPhoneData.type);
    }

    public short getComponentType() {
        return 23;
    }

    public short getElementType() {
        return 10;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.phoneID = dataInputStream.readLong();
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
        dataOutputStream.writeLong(this.phoneID);
        if (null != this.number) {
            dataOutputStream.writeUTF(this.number);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeLong(this.type);
        return true;
    }
}

