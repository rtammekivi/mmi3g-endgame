/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carclimate.SEATCapabilities;

public final class SEATCapabilitiesImpl
extends SEATCapabilities
implements DSIStreamElement {
    public SEATCapabilitiesImpl() {
    }

    public SEATCapabilitiesImpl(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public SEATCapabilitiesImpl(SEATCapabilities sEATCapabilities) {
        super(sEATCapabilities.seatheaterFront, sEATCapabilities.seatheaterRear, sEATCapabilities.seatVentilationFront, sEATCapabilities.seatVentilationRear);
    }

    public short getComponentType() {
        return 30;
    }

    public short getElementType() {
        return 8;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.seatheaterFront = dataInputStream.readInt();
        this.seatheaterRear = dataInputStream.readInt();
        this.seatVentilationFront = dataInputStream.readInt();
        this.seatVentilationRear = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.seatheaterFront);
        dataOutputStream.writeInt(this.seatheaterRear);
        dataOutputStream.writeInt(this.seatVentilationFront);
        dataOutputStream.writeInt(this.seatVentilationRear);
        return true;
    }
}

