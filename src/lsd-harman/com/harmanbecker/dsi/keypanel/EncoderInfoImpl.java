/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.keypanel;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.keypanel.EncoderInfo;

public final class EncoderInfoImpl
extends EncoderInfo
implements DSIStreamElement {
    public EncoderInfoImpl() {
    }

    public EncoderInfoImpl(int n, int n2, byte by) {
        super(n, n2, by);
    }

    public EncoderInfoImpl(EncoderInfo encoderInfo) {
        super(encoderInfo.keyboardID, encoderInfo.keyIndex, encoderInfo.incCounter);
    }

    public short getComponentType() {
        return 8;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.keyboardID = dataInputStream.readInt();
        this.keyIndex = dataInputStream.readInt();
        this.incCounter = dataInputStream.readByte();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.keyboardID);
        dataOutputStream.writeInt(this.keyIndex);
        dataOutputStream.writeByte(this.incCounter);
        return true;
    }
}

