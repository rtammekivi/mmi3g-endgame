/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carservice;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carservice.SBrightness;

public final class SBrightnessImpl
extends SBrightness
implements DSIStreamElement {
    public SBrightnessImpl() {
    }

    public SBrightnessImpl(short s, short s2) {
        super(s, s2);
    }

    public SBrightnessImpl(SBrightness sBrightness) {
        super(sBrightness.clamp_58S, sBrightness.clamp_58D);
    }

    public short getComponentType() {
        return 50;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.clamp_58S = dataInputStream.readShort();
        this.clamp_58D = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.clamp_58S);
        dataOutputStream.writeShort(this.clamp_58D);
        return true;
    }
}

