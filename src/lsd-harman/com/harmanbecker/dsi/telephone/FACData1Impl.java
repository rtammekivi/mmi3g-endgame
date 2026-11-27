/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.FACData1;

public final class FACData1Impl
extends FACData1
implements DSIStreamElement {
    public FACData1Impl() {
    }

    public FACData1Impl(int n, int n2, String string, short s) {
        super(n, n2, string, s);
    }

    public FACData1Impl(FACData1 fACData1) {
        super(fACData1.telFACMode, fACData1.telFacility, fACData1.telFACPwd, fACData1.telClass);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 19;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.telFACMode = dataInputStream.readInt();
        this.telFacility = dataInputStream.readInt();
        try {
            this.telFACPwd = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.telFACPwd = "Invalid String";
        }
        this.telClass = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.telFACMode);
        dataOutputStream.writeInt(this.telFacility);
        if (null != this.telFACPwd) {
            dataOutputStream.writeUTF(this.telFACPwd);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeShort(this.telClass);
        return true;
    }
}

