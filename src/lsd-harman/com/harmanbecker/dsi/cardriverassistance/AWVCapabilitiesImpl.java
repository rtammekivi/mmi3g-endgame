/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.cardriverassistance;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.cardriverassistance.AWVCapabilities;

public final class AWVCapabilitiesImpl
extends AWVCapabilities
implements DSIStreamElement {
    public AWVCapabilitiesImpl() {
    }

    public AWVCapabilitiesImpl(int n, int n2) {
        super(n, n2);
    }

    public AWVCapabilitiesImpl(AWVCapabilities aWVCapabilities) {
        super(aWVCapabilities.system, aWVCapabilities.warning);
    }

    public short getComponentType() {
        return 53;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.system = dataInputStream.readInt();
        this.warning = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.system);
        dataOutputStream.writeInt(this.warning);
        return true;
    }
}

