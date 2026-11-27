/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.timtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.timtuner.TIMMessage;

public final class TIMMessageImpl
extends TIMMessage
implements DSIStreamElement {
    public TIMMessageImpl() {
    }

    public TIMMessageImpl(String string, short s, short s2, short s3, short s4, short s5, short s6, short s7, short s8, int n) {
        super(string, s, s2, s3, s4, s5, s6, s7, s8, n);
    }

    public TIMMessageImpl(TIMMessage tIMMessage) {
        super(tIMMessage.name, tIMMessage.messageID, tIMMessage.lengthSeconds, tIMMessage.lengthMinutes, tIMMessage.recordTimeSeconds, tIMMessage.recordTimeMinutes, tIMMessage.recordTimeHour, tIMMessage.recordTimeDay, tIMMessage.recordTimeMonth, tIMMessage.recordTimeYear);
    }

    public short getComponentType() {
        return 22;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.name = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.name = "Invalid String";
        }
        this.messageID = dataInputStream.readShort();
        this.lengthSeconds = dataInputStream.readShort();
        this.lengthMinutes = dataInputStream.readShort();
        this.recordTimeSeconds = dataInputStream.readShort();
        this.recordTimeMinutes = dataInputStream.readShort();
        this.recordTimeHour = dataInputStream.readShort();
        this.recordTimeDay = dataInputStream.readShort();
        this.recordTimeMonth = dataInputStream.readShort();
        this.recordTimeYear = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.name) {
            dataOutputStream.writeUTF(this.name);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeShort(this.messageID);
        dataOutputStream.writeShort(this.lengthSeconds);
        dataOutputStream.writeShort(this.lengthMinutes);
        dataOutputStream.writeShort(this.recordTimeSeconds);
        dataOutputStream.writeShort(this.recordTimeMinutes);
        dataOutputStream.writeShort(this.recordTimeHour);
        dataOutputStream.writeShort(this.recordTimeDay);
        dataOutputStream.writeShort(this.recordTimeMonth);
        dataOutputStream.writeInt(this.recordTimeYear);
        return true;
    }
}

