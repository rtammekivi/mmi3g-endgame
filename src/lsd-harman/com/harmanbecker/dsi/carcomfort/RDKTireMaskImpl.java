/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carcomfort.RDKTireMask;

public final class RDKTireMaskImpl
extends RDKTireMask
implements DSIStreamElement {
    public RDKTireMaskImpl() {
    }

    public RDKTireMaskImpl(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5) {
        super(bl, bl2, bl3, bl4, bl5);
    }

    public RDKTireMaskImpl(RDKTireMask rDKTireMask) {
        super(rDKTireMask.frontLeftTire, rDKTireMask.frontRightTire, rDKTireMask.rearLeftTire, rDKTireMask.rearRightTire, rDKTireMask.spareWheel);
    }

    public short getComponentType() {
        return 31;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.frontLeftTire = dataInputStream.readBoolean();
        this.frontRightTire = dataInputStream.readBoolean();
        this.rearLeftTire = dataInputStream.readBoolean();
        this.rearRightTire = dataInputStream.readBoolean();
        this.spareWheel = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.frontLeftTire);
        dataOutputStream.writeBoolean(this.frontRightTire);
        dataOutputStream.writeBoolean(this.rearLeftTire);
        dataOutputStream.writeBoolean(this.rearRightTire);
        dataOutputStream.writeBoolean(this.spareWheel);
        return true;
    }
}

