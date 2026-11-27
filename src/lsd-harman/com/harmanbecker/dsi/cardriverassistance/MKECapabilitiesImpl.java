/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.cardriverassistance;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.cardriverassistance.MKECapabilities;

public final class MKECapabilitiesImpl
extends MKECapabilities
implements DSIStreamElement {
    public MKECapabilitiesImpl() {
    }

    public MKECapabilitiesImpl(int n) {
        super(n);
    }

    public MKECapabilitiesImpl(MKECapabilities mKECapabilities) {
        super(mKECapabilities.systemOnOff);
    }

    public short getComponentType() {
        return 53;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.systemOnOff = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.systemOnOff);
        return true;
    }
}

