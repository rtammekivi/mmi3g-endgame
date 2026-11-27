/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.CWResult;

public final class CWResultImpl
extends CWResult
implements DSIStreamElement {
    public CWResultImpl() {
    }

    public CWResultImpl(int n, short s) {
        super(n, s);
    }

    public CWResultImpl(CWResult cWResult) {
        super(cWResult.telCWStatus, cWResult.telClass);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 13;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.telCWStatus = dataInputStream.readInt();
        this.telClass = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.telCWStatus);
        dataOutputStream.writeShort(this.telClass);
        return true;
    }
}

