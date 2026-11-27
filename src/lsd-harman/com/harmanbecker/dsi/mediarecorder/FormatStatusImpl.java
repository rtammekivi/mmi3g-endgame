/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mediarecorder;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mediarecorder.FormatStatus;

public final class FormatStatusImpl
extends FormatStatus
implements DSIStreamElement {
    public FormatStatusImpl() {
    }

    public FormatStatusImpl(long l, long l2, int n) {
        super(l, l2, n);
    }

    public FormatStatusImpl(FormatStatus formatStatus) {
        super(formatStatus.deviceID, formatStatus.mediaID, formatStatus.formatStatus);
    }

    public short getComponentType() {
        return 28;
    }

    public short getElementType() {
        return 14;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.deviceID = dataInputStream.readLong();
        this.mediaID = dataInputStream.readLong();
        this.formatStatus = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.deviceID);
        dataOutputStream.writeLong(this.mediaID);
        dataOutputStream.writeInt(this.formatStatus);
        return true;
    }
}

