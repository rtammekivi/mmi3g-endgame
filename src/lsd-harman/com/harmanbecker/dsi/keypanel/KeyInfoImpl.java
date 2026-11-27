/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.keypanel;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.keypanel.KeyInfo;

public final class KeyInfoImpl
extends KeyInfo
implements DSIStreamElement {
    public KeyInfoImpl() {
    }

    public KeyInfoImpl(int n, int n2, int n3) {
        super(n, n2, n3);
    }

    public KeyInfoImpl(KeyInfo keyInfo) {
        super(keyInfo.keyboardID, keyInfo.keyEvent, keyInfo.keyEventType);
    }

    public short getComponentType() {
        return 8;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.keyboardID = dataInputStream.readInt();
        this.keyEvent = dataInputStream.readInt();
        this.keyEventType = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.keyboardID);
        dataOutputStream.writeInt(this.keyEvent);
        dataOutputStream.writeInt(this.keyEventType);
        return true;
    }
}

