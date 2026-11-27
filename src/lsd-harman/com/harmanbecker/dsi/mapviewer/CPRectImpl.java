/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mapviewer;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mapviewer.CPRect;

public final class CPRectImpl
extends CPRect
implements DSIStreamElement {
    public CPRectImpl() {
    }

    public CPRectImpl(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public CPRectImpl(CPRect cPRect) {
        super(cPRect.kordX, cPRect.kordY, cPRect.diffX, cPRect.diffY);
    }

    public short getComponentType() {
        return 17;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.kordX = dataInputStream.readInt();
        this.kordY = dataInputStream.readInt();
        this.diffX = dataInputStream.readInt();
        this.diffY = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.kordX);
        dataOutputStream.writeInt(this.kordY);
        dataOutputStream.writeInt(this.diffX);
        dataOutputStream.writeInt(this.diffY);
        return true;
    }
}

