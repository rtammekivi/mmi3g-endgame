/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.LockStateStruct;

public final class LockStateStructImpl
extends LockStateStruct
implements DSIStreamElement {
    public LockStateStructImpl() {
    }

    public LockStateStructImpl(int n, int n2) {
        super(n, n2);
    }

    public LockStateStructImpl(LockStateStruct lockStateStruct) {
        super(lockStateStruct.telLockState, lockStateStruct.telRetryCounter);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.telLockState = dataInputStream.readInt();
        this.telRetryCounter = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.telLockState);
        dataOutputStream.writeInt(this.telRetryCounter);
        return true;
    }
}

