/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.dabtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.dabtuner.FrequencyInfo;

public final class FrequencyInfoImpl
extends FrequencyInfo
implements DSIStreamElement {
    public FrequencyInfoImpl() {
    }

    public FrequencyInfoImpl(long l, String string) {
        super(l, string);
    }

    public FrequencyInfoImpl(FrequencyInfo frequencyInfo) {
        super(frequencyInfo.Frequency, frequencyInfo.Label);
    }

    public short getComponentType() {
        return 43;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.Frequency = dataInputStream.readLong();
        try {
            this.Label = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.Label = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.Frequency);
        if (null != this.Label) {
            dataOutputStream.writeUTF(this.Label);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

