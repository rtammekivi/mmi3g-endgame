/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sms;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sms.SMStorage;

public final class SMStorageImpl
extends SMStorage
implements DSIStreamElement {
    public SMStorageImpl() {
    }

    public SMStorageImpl(int n, int n2, int n3) {
        super(n, n2, n3);
    }

    public SMStorageImpl(SMStorage sMStorage) {
        super(sMStorage.location, sMStorage.numStoredSM, sMStorage.maxNumSM);
    }

    public short getComponentType() {
        return 25;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.location = dataInputStream.readInt();
        this.numStoredSM = dataInputStream.readInt();
        this.maxNumSM = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.location);
        dataOutputStream.writeInt(this.numStoredSM);
        dataOutputStream.writeInt(this.maxNumSM);
        return true;
    }
}

