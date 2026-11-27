/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carcomfort.WiperCapabilities;

public final class WiperCapabilitiesImpl
extends WiperCapabilities
implements DSIStreamElement {
    public WiperCapabilitiesImpl() {
    }

    public WiperCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6) {
        super(n, n2, n3, n4, n5, n6);
    }

    public WiperCapabilitiesImpl(WiperCapabilities wiperCapabilities) {
        super(wiperCapabilities.servicePosition, wiperCapabilities.winterPosition, wiperCapabilities.tearsWiping, wiperCapabilities.rearWiping, wiperCapabilities.rainSensor, wiperCapabilities.rainSensorConfig);
    }

    public short getComponentType() {
        return 31;
    }

    public short getElementType() {
        return 13;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.servicePosition = dataInputStream.readInt();
        this.winterPosition = dataInputStream.readInt();
        this.tearsWiping = dataInputStream.readInt();
        this.rearWiping = dataInputStream.readInt();
        this.rainSensor = dataInputStream.readInt();
        this.rainSensorConfig = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.servicePosition);
        dataOutputStream.writeInt(this.winterPosition);
        dataOutputStream.writeInt(this.tearsWiping);
        dataOutputStream.writeInt(this.rearWiping);
        dataOutputStream.writeInt(this.rainSensor);
        dataOutputStream.writeInt(this.rainSensorConfig);
        return true;
    }
}

