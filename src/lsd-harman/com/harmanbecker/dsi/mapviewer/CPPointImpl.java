/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mapviewer;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mapviewer.CPPoint;

public final class CPPointImpl
extends CPPoint
implements DSIStreamElement {
    public CPPointImpl() {
    }

    public CPPointImpl(int n, int n2) {
        super(n, n2);
    }

    public CPPointImpl(CPPoint cPPoint) {
        super(cPPoint.xPos, cPPoint.yPos);
    }

    public short getComponentType() {
        return 17;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.xPos = dataInputStream.readInt();
        this.yPos = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.xPos);
        dataOutputStream.writeInt(this.yPos);
        return true;
    }
}

