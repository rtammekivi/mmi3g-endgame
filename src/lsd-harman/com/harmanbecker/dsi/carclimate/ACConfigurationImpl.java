/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carclimate.ACConfiguration;

public final class ACConfigurationImpl
extends ACConfiguration
implements DSIStreamElement {
    public ACConfigurationImpl() {
    }

    public ACConfigurationImpl(int n, int n2, boolean bl) {
        super(n, n2, bl);
    }

    public ACConfigurationImpl(ACConfiguration aCConfiguration) {
        super(aCConfiguration.vendor, aCConfiguration.numberOfZones, aCConfiguration.externalDisplay);
    }

    public short getComponentType() {
        return 30;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.vendor = dataInputStream.readInt();
        this.numberOfZones = dataInputStream.readInt();
        this.externalDisplay = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.vendor);
        dataOutputStream.writeInt(this.numberOfZones);
        dataOutputStream.writeBoolean(this.externalDisplay);
        return true;
    }
}

