/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sound;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sound.LowerEntInfo;

public final class LowerEntInfoImpl
extends LowerEntInfo
implements DSIStreamElement {
    public LowerEntInfoImpl() {
    }

    public LowerEntInfoImpl(int n, int n2, short s) {
        super(n, n2, s);
    }

    public LowerEntInfoImpl(LowerEntInfo lowerEntInfo) {
        super(lowerEntInfo.connection, lowerEntInfo.entType, lowerEntInfo.volume);
    }

    public short getComponentType() {
        return 7;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.connection = dataInputStream.readInt();
        this.entType = dataInputStream.readInt();
        this.volume = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.connection);
        dataOutputStream.writeInt(this.entType);
        dataOutputStream.writeShort(this.volume);
        return true;
    }
}

