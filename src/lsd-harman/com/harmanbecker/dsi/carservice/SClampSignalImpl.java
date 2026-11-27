/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carservice;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carservice.SClampSignal;

public final class SClampSignalImpl
extends SClampSignal
implements DSIStreamElement {
    public SClampSignalImpl() {
    }

    public SClampSignalImpl(boolean bl, boolean bl2, boolean bl3, boolean bl4) {
        super(bl, bl2, bl3, bl4);
    }

    public SClampSignalImpl(SClampSignal sClampSignal) {
        super(sClampSignal.clamp_S, sClampSignal.clamp_15, sClampSignal.clamp_x, sClampSignal.clamp_50);
    }

    public short getComponentType() {
        return 50;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.clamp_S = dataInputStream.readBoolean();
        this.clamp_15 = dataInputStream.readBoolean();
        this.clamp_x = dataInputStream.readBoolean();
        this.clamp_50 = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.clamp_S);
        dataOutputStream.writeBoolean(this.clamp_15);
        dataOutputStream.writeBoolean(this.clamp_x);
        dataOutputStream.writeBoolean(this.clamp_50);
        return true;
    }
}

