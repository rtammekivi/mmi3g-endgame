/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.media;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.media.Playposition;

public final class PlaypositionImpl
extends Playposition
implements DSIStreamElement {
    public PlaypositionImpl() {
    }

    public PlaypositionImpl(long l, int n) {
        super(l, n);
    }

    public PlaypositionImpl(Playposition playposition) {
        super(playposition.entryID, playposition.timePosition);
    }

    public short getComponentType() {
        return 55;
    }

    public short getElementType() {
        return 10;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.entryID = dataInputStream.readLong();
        this.timePosition = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.entryID);
        dataOutputStream.writeInt(this.timePosition);
        return true;
    }
}

