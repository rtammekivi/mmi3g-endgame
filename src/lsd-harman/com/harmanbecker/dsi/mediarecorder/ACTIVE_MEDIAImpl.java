/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mediarecorder;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mediarecorder.ACTIVE_MEDIA;

public final class ACTIVE_MEDIAImpl
extends ACTIVE_MEDIA
implements DSIStreamElement {
    public ACTIVE_MEDIAImpl() {
    }

    public ACTIVE_MEDIAImpl(long l, long l2) {
        super(l, l2);
    }

    public ACTIVE_MEDIAImpl(ACTIVE_MEDIA aCTIVE_MEDIA) {
        super(aCTIVE_MEDIA.deviceID, aCTIVE_MEDIA.mediaID);
    }

    public short getComponentType() {
        return 28;
    }

    public short getElementType() {
        return 8;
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

