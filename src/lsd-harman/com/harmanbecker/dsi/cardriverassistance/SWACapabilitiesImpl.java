/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.cardriverassistance;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.cardriverassistance.SWACapabilities;

public final class SWACapabilitiesImpl
extends SWACapabilities
implements DSIStreamElement {
    public SWACapabilitiesImpl() {
    }

    public SWACapabilitiesImpl(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public SWACapabilitiesImpl(SWACapabilities sWACapabilities) {
        super(sWACapabilities.brightness, sWACapabilities.warningtime, sWACapabilities.frequence, sWACapabilities.system);
    }

    public short getComponentType() {
        return 53;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.brightness = dataInputStream.readInt();
        this.warningtime = dataInputStream.readInt();
        this.frequence = dataInputStream.readInt();
        this.system = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.brightness);
        dataOutputStream.writeInt(this.warningtime);
        dataOutputStream.writeInt(this.frequence);
        dataOutputStream.writeInt(this.system);
        return true;
    }
}

