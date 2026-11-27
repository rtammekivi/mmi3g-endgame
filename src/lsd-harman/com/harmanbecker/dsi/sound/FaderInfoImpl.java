/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sound;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sound.FaderInfo;

public final class FaderInfoImpl
extends FaderInfo
implements DSIStreamElement {
    public FaderInfoImpl() {
    }

    public FaderInfoImpl(int n, short s) {
        super(n, s);
    }

    public FaderInfoImpl(FaderInfo faderInfo) {
        super(faderInfo.connection, faderInfo.fader);
    }

    public short getComponentType() {
        return 7;
    }

    public short getElementType() {
        return 7;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.connection = dataInputStream.readInt();
        this.fader = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.connection);
        dataOutputStream.writeShort(this.fader);
        return true;
    }
}

