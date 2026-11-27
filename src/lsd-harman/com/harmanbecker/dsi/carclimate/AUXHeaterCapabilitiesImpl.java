/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carclimate.AUXHeaterCapabilities;

public final class AUXHeaterCapabilitiesImpl
extends AUXHeaterCapabilities
implements DSIStreamElement {
    public AUXHeaterCapabilitiesImpl() {
    }

    public AUXHeaterCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        super(n, n2, n3, n4, n5, n6, n7);
    }

    public AUXHeaterCapabilitiesImpl(AUXHeaterCapabilities aUXHeaterCapabilities) {
        super(aUXHeaterCapabilities.auxHeater, aUXHeaterCapabilities.auxVentilation, aUXHeaterCapabilities.operationTime, aUXHeaterCapabilities.timer, aUXHeaterCapabilities.enginePreHeater, aUXHeaterCapabilities.heater, aUXHeaterCapabilities.quickheater);
    }

    public short getComponentType() {
        return 30;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.auxHeater = dataInputStream.readInt();
        this.auxVentilation = dataInputStream.readInt();
        this.operationTime = dataInputStream.readInt();
        this.timer = dataInputStream.readInt();
        this.enginePreHeater = dataInputStream.readInt();
        this.heater = dataInputStream.readInt();
        this.quickheater = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.auxHeater);
        dataOutputStream.writeInt(this.auxVentilation);
        dataOutputStream.writeInt(this.operationTime);
        dataOutputStream.writeInt(this.timer);
        dataOutputStream.writeInt(this.enginePreHeater);
        dataOutputStream.writeInt(this.heater);
        dataOutputStream.writeInt(this.quickheater);
        return true;
    }
}

