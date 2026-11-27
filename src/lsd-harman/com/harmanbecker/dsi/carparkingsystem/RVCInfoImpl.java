/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carparkingsystem;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carparkingsystem.RVCInfo;

public final class RVCInfoImpl
extends RVCInfo
implements DSIStreamElement {
    public RVCInfoImpl() {
    }

    public RVCInfoImpl(boolean bl, boolean bl2, boolean bl3) {
        super(bl, bl2, bl3);
    }

    public RVCInfoImpl(RVCInfo rVCInfo) {
        super(rVCInfo.trailerHitched, rVCInfo.trunkOpen, rVCInfo.speedToHigh);
    }

    public short getComponentType() {
        return 32;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.trailerHitched = dataInputStream.readBoolean();
        this.trunkOpen = dataInputStream.readBoolean();
        this.speedToHigh = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.trailerHitched);
        dataOutputStream.writeBoolean(this.trunkOpen);
        dataOutputStream.writeBoolean(this.speedToHigh);
        return true;
    }
}

