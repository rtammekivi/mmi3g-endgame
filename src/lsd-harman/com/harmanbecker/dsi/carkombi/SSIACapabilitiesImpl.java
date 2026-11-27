/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SSIACapabilities;

public final class SSIACapabilitiesImpl
extends SSIACapabilities
implements DSIStreamElement {
    public SSIACapabilitiesImpl() {
    }

    public SSIACapabilitiesImpl(int n, int n2, int n3, int n4, int n5, boolean bl) {
        super(n, n2, n3, n4, n5, bl);
    }

    public SSIACapabilitiesImpl(SSIACapabilities sSIACapabilities) {
        super(sSIACapabilities.serviceDistance, sSIACapabilities.serviceTime, sSIACapabilities.oilDistance, sSIACapabilities.oilTime, sSIACapabilities.oilReset, sSIACapabilities.sIAType);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 12;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.serviceDistance = dataInputStream.readInt();
        this.serviceTime = dataInputStream.readInt();
        this.oilDistance = dataInputStream.readInt();
        this.oilTime = dataInputStream.readInt();
        this.oilReset = dataInputStream.readInt();
        this.sIAType = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.serviceDistance);
        dataOutputStream.writeInt(this.serviceTime);
        dataOutputStream.writeInt(this.oilDistance);
        dataOutputStream.writeInt(this.oilTime);
        dataOutputStream.writeInt(this.oilReset);
        dataOutputStream.writeBoolean(this.sIAType);
        return true;
    }
}

