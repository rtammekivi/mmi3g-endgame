/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.timtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.timtuner.TIMStatus;

public final class TIMStatusImpl
extends TIMStatus
implements DSIStreamElement {
    public TIMStatusImpl() {
    }

    public TIMStatusImpl(int n, int n2) {
        super(n, n2);
    }

    public TIMStatusImpl(TIMStatus tIMStatus) {
        super(tIMStatus.status, tIMStatus.timePosition);
    }

    public short getComponentType() {
        return 22;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.status = dataInputStream.readInt();
        this.timePosition = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.status);
        dataOutputStream.writeInt(this.timePosition);
        return true;
    }
}

