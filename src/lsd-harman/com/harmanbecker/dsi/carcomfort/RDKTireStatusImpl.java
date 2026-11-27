/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carcomfort.RDKTireStatus;

public final class RDKTireStatusImpl
extends RDKTireStatus
implements DSIStreamElement {
    public RDKTireStatusImpl() {
    }

    public RDKTireStatusImpl(int n, int n2, int n3, int n4, int n5) {
        super(n, n2, n3, n4, n5);
    }

    public RDKTireStatusImpl(RDKTireStatus rDKTireStatus) {
        super(rDKTireStatus.frontLeftTire, rDKTireStatus.frontRightTire, rDKTireStatus.rearLeftTire, rDKTireStatus.rearRightTire, rDKTireStatus.spareWheel);
    }

    public short getComponentType() {
        return 31;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.frontLeftTire = dataInputStream.readInt();
        this.frontRightTire = dataInputStream.readInt();
        this.rearLeftTire = dataInputStream.readInt();
        this.rearRightTire = dataInputStream.readInt();
        this.spareWheel = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.frontLeftTire);
        dataOutputStream.writeInt(this.frontRightTire);
        dataOutputStream.writeInt(this.rearLeftTire);
        dataOutputStream.writeInt(this.rearRightTire);
        dataOutputStream.writeInt(this.spareWheel);
        return true;
    }
}

