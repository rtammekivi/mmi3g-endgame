/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carcomfort.DoorLockingFunctionality;

public final class DoorLockingFunctionalityImpl
extends DoorLockingFunctionality
implements DSIStreamElement {
    public DoorLockingFunctionalityImpl() {
    }

    public DoorLockingFunctionalityImpl(boolean bl, boolean bl2, boolean bl3, boolean bl4) {
        super(bl, bl2, bl3, bl4);
    }

    public DoorLockingFunctionalityImpl(DoorLockingFunctionality doorLockingFunctionality) {
        super(doorLockingFunctionality.coDriverDoor, doorLockingFunctionality.doorRearLeft, doorLockingFunctionality.doorRearRight, doorLockingFunctionality.oneDoor);
    }

    public short getComponentType() {
        return 31;
    }

    public short getElementType() {
        return 11;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.coDriverDoor = dataInputStream.readBoolean();
        this.doorRearLeft = dataInputStream.readBoolean();
        this.doorRearRight = dataInputStream.readBoolean();
        this.oneDoor = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.coDriverDoor);
        dataOutputStream.writeBoolean(this.doorRearLeft);
        dataOutputStream.writeBoolean(this.doorRearRight);
        dataOutputStream.writeBoolean(this.oneDoor);
        return true;
    }
}

