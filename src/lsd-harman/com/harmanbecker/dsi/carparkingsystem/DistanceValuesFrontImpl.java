/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carparkingsystem;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carparkingsystem.DistanceValuesFront;

public final class DistanceValuesFrontImpl
extends DistanceValuesFront
implements DSIStreamElement {
    public DistanceValuesFrontImpl() {
    }

    public DistanceValuesFrontImpl(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public DistanceValuesFrontImpl(DistanceValuesFront distanceValuesFront) {
        super(distanceValuesFront.distanceLeft, distanceValuesFront.distanceMiddleLeft, distanceValuesFront.distanceMiddleRight, distanceValuesFront.distanceRight);
    }

    public short getComponentType() {
        return 32;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.distanceLeft = dataInputStream.readInt();
        this.distanceMiddleLeft = dataInputStream.readInt();
        this.distanceMiddleRight = dataInputStream.readInt();
        this.distanceRight = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.distanceLeft);
        dataOutputStream.writeInt(this.distanceMiddleLeft);
        dataOutputStream.writeInt(this.distanceMiddleRight);
        dataOutputStream.writeInt(this.distanceRight);
        return true;
    }
}

