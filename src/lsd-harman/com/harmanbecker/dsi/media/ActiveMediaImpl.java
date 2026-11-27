/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.media;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.media.ActiveMedia;

public final class ActiveMediaImpl
extends ActiveMedia
implements DSIStreamElement {
    public ActiveMediaImpl() {
    }

    public ActiveMediaImpl(long l, long l2) {
        super(l, l2);
    }

    public ActiveMediaImpl(ActiveMedia activeMedia) {
        super(activeMedia.deviceID, activeMedia.mediaID);
    }

    public short getComponentType() {
        return 55;
    }

    public short getElementType() {
        return 16;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.deviceID = dataInputStream.readLong();
        this.mediaID = dataInputStream.readLong();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.deviceID);
        dataOutputStream.writeLong(this.mediaID);
        return true;
    }
}

