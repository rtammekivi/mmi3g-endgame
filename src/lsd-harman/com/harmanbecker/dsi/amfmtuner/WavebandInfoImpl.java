/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.amfmtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.amfmtuner.WavebandInfo;

public final class WavebandInfoImpl
extends WavebandInfo
implements DSIStreamElement {
    public WavebandInfoImpl() {
    }

    public WavebandInfoImpl(int n, long l, long l2, long l3, long l4) {
        super(n, l, l2, l3, l4);
    }

    public WavebandInfoImpl(WavebandInfo wavebandInfo) {
        super(wavebandInfo.waveband, wavebandInfo.lowerLimit, wavebandInfo.upperLimit, wavebandInfo.stepWidth, wavebandInfo.multiplier);
    }

    public short getComponentType() {
        return 3;
    }

    public short getElementType() {
        return 7;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.waveband = dataInputStream.readInt();
        this.lowerLimit = dataInputStream.readLong();
        this.upperLimit = dataInputStream.readLong();
        this.stepWidth = dataInputStream.readLong();
        this.multiplier = dataInputStream.readLong();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.waveband);
        dataOutputStream.writeLong(this.lowerLimit);
        dataOutputStream.writeLong(this.upperLimit);
        dataOutputStream.writeLong(this.stepWidth);
        dataOutputStream.writeLong(this.multiplier);
        return true;
    }
}

