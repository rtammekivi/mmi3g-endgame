/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mapviewer;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;

public final class CPNavLocationWgs84Impl
extends CPNavLocationWgs84
implements DSIStreamElement {
    public CPNavLocationWgs84Impl() {
    }

    public CPNavLocationWgs84Impl(int n, int n2) {
        super(n, n2);
    }

    public CPNavLocationWgs84Impl(CPNavLocationWgs84 cPNavLocationWgs84) {
        super(cPNavLocationWgs84.Longitude, cPNavLocationWgs84.Latitude);
    }

    public short getComponentType() {
        return 17;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.Longitude = dataInputStream.readInt();
        this.Latitude = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.Longitude);
        dataOutputStream.writeInt(this.Latitude);
        return true;
    }
}

