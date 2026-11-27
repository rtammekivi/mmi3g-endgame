/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.addressbook;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.addressbook.ADBDataSet;

public final class ADBDataSetImpl
extends ADBDataSet
implements DSIStreamElement {
    public ADBDataSetImpl() {
    }

    public ADBDataSetImpl(long l, int n, long l2, String string, int n2, int n3, int n4, int n5) {
        super(l, n, l2, string, n2, n3, n4, n5);
    }

    public ADBDataSetImpl(ADBDataSet aDBDataSet) {
        super(aDBDataSet.entryID, aDBDataSet.entryPosition, aDBDataSet.entryType, aDBDataSet.generalDescription, aDBDataSet.voiceTagID, aDBDataSet.phoneCount, aDBDataSet.navigable, aDBDataSet.topDestination);
    }

    public short getComponentType() {
        return 23;
    }

    public short getElementType() {
        return 8;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.entryID = dataInputStream.readLong();
        this.entryPosition = dataInputStream.readInt();
        this.entryType = dataInputStream.readLong();
        try {
            this.generalDescription = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.generalDescription = "Invalid String";
        }
        this.voiceTagID = dataInputStream.readInt();
        this.phoneCount = dataInputStream.readInt();
        this.navigable = dataInputStream.readInt();
        this.topDestination = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.entryID);
        dataOutputStream.writeInt(this.entryPosition);
        dataOutputStream.writeLong(this.entryType);
        if (null != this.generalDescription) {
            dataOutputStream.writeUTF(this.generalDescription);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.voiceTagID);
        dataOutputStream.writeInt(this.phoneCount);
        dataOutputStream.writeInt(this.navigable);
        dataOutputStream.writeInt(this.topDestination);
        return true;
    }
}

