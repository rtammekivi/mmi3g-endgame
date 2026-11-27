/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sound;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sound.RangeInfo;

public final class RangeInfoImpl
extends RangeInfo
implements DSIStreamElement {
    public RangeInfoImpl() {
    }

    public RangeInfoImpl(short s, short s2) {
        super(s, s2);
    }

    public RangeInfoImpl(RangeInfo rangeInfo) {
        super(rangeInfo.minRange, rangeInfo.maxRange);
    }

    public short getComponentType() {
        return 7;
    }

    public short getElementType() {
        return 14;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.minRange = dataInputStream.readShort();
        this.maxRange = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.minRange);
        dataOutputStream.writeShort(this.maxRange);
        return true;
    }
}

