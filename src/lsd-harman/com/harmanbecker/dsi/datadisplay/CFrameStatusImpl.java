/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.datadisplay;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.datadisplay.CFrameStatus;

public final class CFrameStatusImpl
extends CFrameStatus
implements DSIStreamElement {
    public CFrameStatusImpl() {
    }

    public CFrameStatusImpl(int n, int n2) {
        super(n, n2);
    }

    public CFrameStatusImpl(CFrameStatus cFrameStatus) {
        super(cFrameStatus.visibility, cFrameStatus.reason);
    }

    public short getComponentType() {
        return 20;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.visibility = dataInputStream.readInt();
        this.reason = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.visibility);
        dataOutputStream.writeInt(this.reason);
        return true;
    }
}

