/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.FACData2;

public final class FACData2Impl
extends FACData2
implements DSIStreamElement {
    public FACData2Impl() {
    }

    public FACData2Impl(int n, int n2, short s) {
        super(n, n2, s);
    }

    public FACData2Impl(FACData2 fACData2) {
        super(fACData2.telFACStatus, fACData2.telFacility, fACData2.telClass);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 21;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.telFACStatus = dataInputStream.readInt();
        this.telFacility = dataInputStream.readInt();
        this.telClass = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.telFACStatus);
        dataOutputStream.writeInt(this.telFacility);
        dataOutputStream.writeShort(this.telClass);
        return true;
    }
}

