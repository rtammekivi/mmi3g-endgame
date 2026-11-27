/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.cardriverassistance;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.cardriverassistance.ACCCapabilities;

public final class ACCCapabilitiesImpl
extends ACCCapabilities
implements DSIStreamElement {
    public ACCCapabilitiesImpl() {
    }

    public ACCCapabilitiesImpl(int n, int n2, int n3, boolean bl) {
        super(n, n2, n3, bl);
    }

    public ACCCapabilitiesImpl(ACCCapabilities aCCCapabilities) {
        super(aCCCapabilities.gongVolume, aCCCapabilities.timegap, aCCCapabilities.drivingProgram, aCCCapabilities.engineFlag);
    }

    public short getComponentType() {
        return 53;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.gongVolume = dataInputStream.readInt();
        this.timegap = dataInputStream.readInt();
        this.drivingProgram = dataInputStream.readInt();
        this.engineFlag = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.gongVolume);
        dataOutputStream.writeInt(this.timegap);
        dataOutputStream.writeInt(this.drivingProgram);
        dataOutputStream.writeBoolean(this.engineFlag);
        return true;
    }
}

