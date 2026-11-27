/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.PosPosition;

public final class PosPositionImpl
extends PosPosition
implements DSIStreamElement {
    public PosPositionImpl() {
    }

    public PosPositionImpl(int n, int n2, int n3, int n4, int n5) {
        super(n, n2, n3, n4, n5);
    }

    public PosPositionImpl(PosPosition posPosition) {
        super(posPosition.longitude, posPosition.latitude, posPosition.heading, posPosition.speed, posPosition.reliability);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 16;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.longitude = dataInputStream.readInt();
        this.latitude = dataInputStream.readInt();
        this.heading = dataInputStream.readInt();
        this.speed = dataInputStream.readInt();
        this.reliability = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.longitude);
        dataOutputStream.writeInt(this.latitude);
        dataOutputStream.writeInt(this.heading);
        dataOutputStream.writeInt(this.speed);
        dataOutputStream.writeInt(this.reliability);
        return true;
    }
}

