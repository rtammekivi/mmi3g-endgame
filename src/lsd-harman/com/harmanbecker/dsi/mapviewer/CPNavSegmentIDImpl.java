/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mapviewer;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mapviewer.CPNavSegmentID;

public final class CPNavSegmentIDImpl
extends CPNavSegmentID
implements DSIStreamElement {
    public CPNavSegmentIDImpl() {
    }

    public CPNavSegmentIDImpl(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public CPNavSegmentIDImpl(CPNavSegmentID cPNavSegmentID) {
        super(cPNavSegmentID.l0, cPNavSegmentID.l1, cPNavSegmentID.l2, cPNavSegmentID.l3);
    }

    public short getComponentType() {
        return 17;
    }

    public short getElementType() {
        return 18;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.l0 = dataInputStream.readInt();
        this.l1 = dataInputStream.readInt();
        this.l2 = dataInputStream.readInt();
        this.l3 = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.l0);
        dataOutputStream.writeInt(this.l1);
        dataOutputStream.writeInt(this.l2);
        dataOutputStream.writeInt(this.l3);
        return true;
    }
}

