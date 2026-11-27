/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.LISpellerData;

public final class LISpellerDataImpl
extends LISpellerData
implements DSIStreamElement {
    public LISpellerDataImpl() {
    }

    public LISpellerDataImpl(short[] sArray) {
        super(sArray);
    }

    public LISpellerDataImpl(LISpellerData lISpellerData) {
        super(lISpellerData.spellerStateData);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 20;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        int n = dataInputStream.readInt();
        this.spellerStateData = new short[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                this.spellerStateData[i] = dataInputStream.readShort();
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.spellerStateData) {
            dataOutputStream.writeInt(this.spellerStateData.length);
            for (int i = 0; i < this.spellerStateData.length; ++i) {
                dataOutputStream.writeShort(this.spellerStateData[i]);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

