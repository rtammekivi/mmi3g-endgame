/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carcomfort.DoorLockingComfort;

public final class DoorLockingComfortImpl
extends DoorLockingComfort
implements DSIStreamElement {
    public DoorLockingComfortImpl() {
    }

    public DoorLockingComfortImpl(boolean bl, boolean bl2) {
        super(bl, bl2);
    }

    public DoorLockingComfortImpl(DoorLockingComfort doorLockingComfort) {
        super(doorLockingComfort.frontDoors, doorLockingComfort.rearDoors);
    }

    public short getComponentType() {
        return 31;
    }

    public short getElementType() {
        return 12;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.frontDoors = dataInputStream.readBoolean();
        this.rearDoors = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.frontDoors);
        dataOutputStream.writeBoolean(this.rearDoors);
        return true;
    }
}

