/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.CallDuration;

public final class CallDurationImpl
extends CallDuration
implements DSIStreamElement {
    public CallDurationImpl() {
    }

    public CallDurationImpl(short s, int n) {
        super(s, n);
    }

    public CallDurationImpl(CallDuration callDuration) {
        super(callDuration.telCallID, callDuration.telElapsedTime);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 11;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.telCallID = dataInputStream.readShort();
        this.telElapsedTime = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.telCallID);
        dataOutputStream.writeInt(this.telElapsedTime);
        return true;
    }
}

