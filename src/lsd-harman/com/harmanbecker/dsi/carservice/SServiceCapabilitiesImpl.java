/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carservice;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carservice.SServiceCapabilities;

public final class SServiceCapabilitiesImpl
extends SServiceCapabilities
implements DSIStreamElement {
    public SServiceCapabilitiesImpl() {
    }

    public SServiceCapabilitiesImpl(int n, int n2, int n3, int n4, int n5) {
        super(n, n2, n3, n4, n5);
    }

    public SServiceCapabilitiesImpl(SServiceCapabilities sServiceCapabilities) {
        super(sServiceCapabilities.vIN, sServiceCapabilities.oilLevel, sServiceCapabilities.batteryChargeState, sServiceCapabilities.aPSAudioMute, sServiceCapabilities.displayTurnMechnic);
    }

    public short getComponentType() {
        return 50;
    }

    public short getElementType() {
        return 7;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.vIN = dataInputStream.readInt();
        this.oilLevel = dataInputStream.readInt();
        this.batteryChargeState = dataInputStream.readInt();
        this.aPSAudioMute = dataInputStream.readInt();
        this.displayTurnMechnic = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.vIN);
        dataOutputStream.writeInt(this.oilLevel);
        dataOutputStream.writeInt(this.batteryChargeState);
        dataOutputStream.writeInt(this.aPSAudioMute);
        dataOutputStream.writeInt(this.displayTurnMechnic);
        return true;
    }
}

