/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.SegmentID;

public final class SegmentIDImpl
extends SegmentID
implements DSIStreamElement {
    public SegmentIDImpl() {
    }

    public SegmentIDImpl(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public SegmentIDImpl(SegmentID segmentID) {
        super(segmentID.l0, segmentID.l1, segmentID.l2, segmentID.l3);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 6;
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

