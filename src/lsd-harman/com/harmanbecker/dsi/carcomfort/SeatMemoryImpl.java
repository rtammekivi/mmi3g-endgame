/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carcomfort.SeatMemory;

public final class SeatMemoryImpl
extends SeatMemory
implements DSIStreamElement {
    public SeatMemoryImpl() {
    }

    public SeatMemoryImpl(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8) {
        super(bl, bl2, bl3, bl4, bl5, bl6, bl7, bl8);
    }

    public SeatMemoryImpl(SeatMemory seatMemory) {
        super(seatMemory.fPIUserMemory0, seatMemory.fPIUserMemory1, seatMemory.fPIUserMemory2, seatMemory.fPIUserMemory3, seatMemory.radioKeyMemory0, seatMemory.radioKeyMemory1, seatMemory.radioKeyMemory2, seatMemory.radioKeyMemory3);
    }

    public short getComponentType() {
        return 31;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.fPIUserMemory0 = dataInputStream.readBoolean();
        this.fPIUserMemory1 = dataInputStream.readBoolean();
        this.fPIUserMemory2 = dataInputStream.readBoolean();
        this.fPIUserMemory3 = dataInputStream.readBoolean();
        this.radioKeyMemory0 = dataInputStream.readBoolean();
        this.radioKeyMemory1 = dataInputStream.readBoolean();
        this.radioKeyMemory2 = dataInputStream.readBoolean();
        this.radioKeyMemory3 = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.fPIUserMemory0);
        dataOutputStream.writeBoolean(this.fPIUserMemory1);
        dataOutputStream.writeBoolean(this.fPIUserMemory2);
        dataOutputStream.writeBoolean(this.fPIUserMemory3);
        dataOutputStream.writeBoolean(this.radioKeyMemory0);
        dataOutputStream.writeBoolean(this.radioKeyMemory1);
        dataOutputStream.writeBoolean(this.radioKeyMemory2);
        dataOutputStream.writeBoolean(this.radioKeyMemory3);
        return true;
    }
}

