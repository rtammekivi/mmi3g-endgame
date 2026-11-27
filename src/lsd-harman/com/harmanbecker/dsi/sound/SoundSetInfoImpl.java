/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sound;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sound.SoundSetInfo;

public final class SoundSetInfoImpl
extends SoundSetInfo
implements DSIStreamElement {
    public SoundSetInfoImpl() {
    }

    public SoundSetInfoImpl(int n, int n2) {
        super(n, n2);
    }

    public SoundSetInfoImpl(SoundSetInfo soundSetInfo) {
        super(soundSetInfo.connection, soundSetInfo.set);
    }

    public short getComponentType() {
        return 7;
    }

    public short getElementType() {
        return 12;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.connection = dataInputStream.readInt();
        this.set = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.connection);
        dataOutputStream.writeInt(this.set);
        return true;
    }
}

