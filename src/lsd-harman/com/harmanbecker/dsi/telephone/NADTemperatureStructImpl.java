/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.NADTemperatureStruct;

public final class NADTemperatureStructImpl
extends NADTemperatureStruct
implements DSIStreamElement {
    public NADTemperatureStructImpl() {
    }

    public NADTemperatureStructImpl(short s, int n) {
        super(s, n);
    }

    public NADTemperatureStructImpl(NADTemperatureStruct nADTemperatureStruct) {
        super(nADTemperatureStruct.telNADTemperature, nADTemperatureStruct.telNADTemperatureLevel);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.telNADTemperature = dataInputStream.readShort();
        this.telNADTemperatureLevel = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.telNADTemperature);
        dataOutputStream.writeInt(this.telNADTemperatureLevel);
        return true;
    }
}

