/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mediarecorder;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mediarecorder.MediaInfo;

public final class MediaInfoImpl
extends MediaInfo
implements DSIStreamElement {
    public MediaInfoImpl() {
    }

    public MediaInfoImpl(long l, long l2, int n, String string, String string2, int n2) {
        super(l, l2, n, string, string2, n2);
    }

    public MediaInfoImpl(MediaInfo mediaInfo) {
        super(mediaInfo.deviceID, mediaInfo.mediaID, mediaInfo.mediaType, mediaInfo.uniqueMediaID, mediaInfo.name, mediaInfo.flags);
    }

    public short getComponentType() {
        return 28;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.deviceID = dataInputStream.readLong();
        this.mediaID = dataInputStream.readLong();
        this.mediaType = dataInputStream.readInt();
        try {
            this.uniqueMediaID = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.uniqueMediaID = "Invalid String";
        }
        try {
            this.name = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.name = "Invalid String";
        }
        this.flags = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.deviceID);
        dataOutputStream.writeLong(this.mediaID);
        dataOutputStream.writeInt(this.mediaType);
        if (null != this.uniqueMediaID) {
            dataOutputStream.writeUTF(this.uniqueMediaID);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.name) {
            dataOutputStream.writeUTF(this.name);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.flags);
        return true;
    }
}

