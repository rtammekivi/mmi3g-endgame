/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.timtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.timtuner.TIMMemoUsage;

public final class TIMMemoUsageImpl
extends TIMMemoUsage
implements DSIStreamElement {
    public TIMMemoUsageImpl() {
    }

    public TIMMemoUsageImpl(short s, short s2) {
        super(s, s2);
    }

    public TIMMemoUsageImpl(TIMMemoUsage tIMMemoUsage) {
        super(tIMMemoUsage.memoUsage, tIMMemoUsage.freeListRows);
    }

    public short getComponentType() {
        return 22;
    }

    public short getElementType() {
        return 7;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.memoUsage = dataInputStream.readShort();
        this.freeListRows = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.memoUsage);
        dataOutputStream.writeShort(this.freeListRows);
        return true;
    }
}

