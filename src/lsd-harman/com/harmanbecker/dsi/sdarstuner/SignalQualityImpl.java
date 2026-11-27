/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sdarstuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sdarstuner.SignalQuality;

public final class SignalQualityImpl
extends SignalQuality
implements DSIStreamElement {
    public SignalQualityImpl() {
    }

    public SignalQualityImpl(int n, int n2, int n3) {
        super(n, n2, n3);
    }

    public SignalQualityImpl(SignalQuality signalQuality) {
        super(signalQuality.CompositeQuality, signalQuality.SatelliteQuality, signalQuality.TerrestrialQuality);
    }

    public short getComponentType() {
        return 44;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.CompositeQuality = dataInputStream.readInt();
        this.SatelliteQuality = dataInputStream.readInt();
        this.TerrestrialQuality = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.CompositeQuality);
        dataOutputStream.writeInt(this.SatelliteQuality);
        dataOutputStream.writeInt(this.TerrestrialQuality);
        return true;
    }
}

