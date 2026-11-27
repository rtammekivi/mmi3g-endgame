/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.carcomfort.RDKTireMaskImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carcomfort.RDKCapabilities;
import org.dsi.ifc.carcomfort.RDKTireMask;

public final class RDKCapabilitiesImpl
extends RDKCapabilities
implements DSIStreamElement {
    public RDKCapabilitiesImpl() {
    }

    public RDKCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, RDKTireMask rDKTireMask) {
        super(n, n2, n3, n4, n5, rDKTireMask);
    }

    public RDKCapabilitiesImpl(RDKCapabilities rDKCapabilities) {
        super(rDKCapabilities.displayMode, rDKCapabilities.displayPressure, rDKCapabilities.savePressureValues, rDKCapabilities.educateSensors, rDKCapabilities.system, rDKCapabilities.tireMask);
    }

    public short getComponentType() {
        return 31;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.displayMode = dataInputStream.readInt();
        this.displayPressure = dataInputStream.readInt();
        this.savePressureValues = dataInputStream.readInt();
        this.educateSensors = dataInputStream.readInt();
        this.system = dataInputStream.readInt();
        RDKTireMaskImpl rDKTireMaskImpl = new RDKTireMaskImpl();
        rDKTireMaskImpl.decodePayload(dataInputStream);
        this.tireMask = rDKTireMaskImpl;
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.displayMode);
        dataOutputStream.writeInt(this.displayPressure);
        dataOutputStream.writeInt(this.savePressureValues);
        dataOutputStream.writeInt(this.educateSensors);
        dataOutputStream.writeInt(this.system);
        if (null != this.tireMask) {
            RDKTireMaskImpl rDKTireMaskImpl = new RDKTireMaskImpl(this.tireMask);
            rDKTireMaskImpl.encodePayload(dataOutputStream);
        } else {
            RDKTireMaskImpl rDKTireMaskImpl = new RDKTireMaskImpl(this.tireMask);
            rDKTireMaskImpl.encodePayload(dataOutputStream);
        }
        return true;
    }
}

