/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.CFData1;

public final class CFData1Impl
extends CFData1
implements DSIStreamElement {
    public CFData1Impl() {
    }

    public CFData1Impl(int n, int n2, String string, short s, short s2, short s3) {
        super(n, n2, string, s, s2, s3);
    }

    public CFData1Impl(CFData1 cFData1) {
        super(cFData1.telCFMode, cFData1.telCFCondition, cFData1.telCFNumber, cFData1.telClass, cFData1.telNumType, cFData1.telCFTime);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 15;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.telCFMode = dataInputStream.readInt();
        this.telCFCondition = dataInputStream.readInt();
        try {
            this.telCFNumber = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.telCFNumber = "Invalid String";
        }
        this.telClass = dataInputStream.readShort();
        this.telNumType = dataInputStream.readShort();
        this.telCFTime = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.telCFMode);
        dataOutputStream.writeInt(this.telCFCondition);
        if (null != this.telCFNumber) {
            dataOutputStream.writeUTF(this.telCFNumber);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeShort(this.telClass);
        dataOutputStream.writeShort(this.telNumType);
        dataOutputStream.writeShort(this.telCFTime);
        return true;
    }
}

