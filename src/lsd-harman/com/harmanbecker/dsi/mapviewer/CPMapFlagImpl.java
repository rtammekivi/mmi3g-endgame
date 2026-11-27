/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mapviewer;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mapviewer.CPMapFlag;

public final class CPMapFlagImpl
extends CPMapFlag
implements DSIStreamElement {
    public CPMapFlagImpl() {
    }

    public CPMapFlagImpl(int n, int n2, int n3, long l) {
        super(n, n2, n3, l);
    }

    public CPMapFlagImpl(CPMapFlag cPMapFlag) {
        super(cPMapFlag.geoX, cPMapFlag.geoY, cPMapFlag.styleIndex, cPMapFlag.handle);
    }

    public short getComponentType() {
        return 17;
    }

    public short getElementType() {
        return 12;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.geoX = dataInputStream.readInt();
        this.geoY = dataInputStream.readInt();
        this.styleIndex = dataInputStream.readInt();
        this.handle = dataInputStream.readLong();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.geoX);
        dataOutputStream.writeInt(this.geoY);
        dataOutputStream.writeInt(this.styleIndex);
        dataOutputStream.writeLong(this.handle);
        return true;
    }
}

