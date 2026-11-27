/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sound;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sound.TrebleInfo;

public final class TrebleInfoImpl
extends TrebleInfo
implements DSIStreamElement {
    public TrebleInfoImpl() {
    }

    public TrebleInfoImpl(int n, short s) {
        super(n, s);
    }

    public TrebleInfoImpl(TrebleInfo trebleInfo) {
        super(trebleInfo.connection, trebleInfo.treble);
    }

    public short getComponentType() {
        return 7;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.connection = dataInputStream.readInt();
        this.treble = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.connection);
        dataOutputStream.writeShort(this.treble);
        return true;
    }
}

