/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.media;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.media.PlaybackMode;

public final class PlaybackModeImpl
extends PlaybackMode
implements DSIStreamElement {
    public PlaybackModeImpl() {
    }

    public PlaybackModeImpl(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public PlaybackModeImpl(PlaybackMode playbackMode) {
        super(playbackMode.modeID, playbackMode.scope, playbackMode.modeFlag, playbackMode.extraTag);
    }

    public short getComponentType() {
        return 55;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.modeID = dataInputStream.readInt();
        this.scope = dataInputStream.readInt();
        this.modeFlag = dataInputStream.readInt();
        this.extraTag = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.modeID);
        dataOutputStream.writeInt(this.scope);
        dataOutputStream.writeInt(this.modeFlag);
        dataOutputStream.writeInt(this.extraTag);
        return true;
    }
}

