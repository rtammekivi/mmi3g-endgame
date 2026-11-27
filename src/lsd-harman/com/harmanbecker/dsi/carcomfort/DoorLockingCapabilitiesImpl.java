/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carcomfort.DoorLockingCapabilities;

public final class DoorLockingCapabilitiesImpl
extends DoorLockingCapabilities
implements DSIStreamElement {
    public DoorLockingCapabilitiesImpl() {
    }

    public DoorLockingCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, int n12, int n13, int n14) {
        super(n, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, n12, n13, n14);
    }

    public DoorLockingCapabilitiesImpl(DoorLockingCapabilities doorLockingCapabilities) {
        super(doorLockingCapabilities.numberOfDoors, doorLockingCapabilities.numberOfWindows, doorLockingCapabilities.heckRollo, doorLockingCapabilities.heckLock, doorLockingCapabilities.autoLock, doorLockingCapabilities.mirrorProtection, doorLockingCapabilities.theftWarning, doorLockingCapabilities.comfortOpenFront, doorLockingCapabilities.comfortOpenRear, doorLockingCapabilities.comfortOpenSunRoof, doorLockingCapabilities.doorlockingRearDoorLeft, doorLockingCapabilities.doorlockingRearDoorRight, doorLockingCapabilities.doorlockingOneDoor, doorLockingCapabilities.doorlockingCoDriver);
    }

    public short getComponentType() {
        return 31;
    }

    public short getElementType() {
        return 10;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.numberOfDoors = dataInputStream.readInt();
        this.numberOfWindows = dataInputStream.readInt();
        this.heckRollo = dataInputStream.readInt();
        this.heckLock = dataInputStream.readInt();
        this.autoLock = dataInputStream.readInt();
        this.mirrorProtection = dataInputStream.readInt();
        this.theftWarning = dataInputStream.readInt();
        this.comfortOpenFront = dataInputStream.readInt();
        this.comfortOpenRear = dataInputStream.readInt();
        this.comfortOpenSunRoof = dataInputStream.readInt();
        this.doorlockingRearDoorLeft = dataInputStream.readInt();
        this.doorlockingRearDoorRight = dataInputStream.readInt();
        this.doorlockingOneDoor = dataInputStream.readInt();
        this.doorlockingCoDriver = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.numberOfDoors);
        dataOutputStream.writeInt(this.numberOfWindows);
        dataOutputStream.writeInt(this.heckRollo);
        dataOutputStream.writeInt(this.heckLock);
        dataOutputStream.writeInt(this.autoLock);
        dataOutputStream.writeInt(this.mirrorProtection);
        dataOutputStream.writeInt(this.theftWarning);
        dataOutputStream.writeInt(this.comfortOpenFront);
        dataOutputStream.writeInt(this.comfortOpenRear);
        dataOutputStream.writeInt(this.comfortOpenSunRoof);
        dataOutputStream.writeInt(this.doorlockingRearDoorLeft);
        dataOutputStream.writeInt(this.doorlockingRearDoorRight);
        dataOutputStream.writeInt(this.doorlockingOneDoor);
        dataOutputStream.writeInt(this.doorlockingCoDriver);
        return true;
    }
}

