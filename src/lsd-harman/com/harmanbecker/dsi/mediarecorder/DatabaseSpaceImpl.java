/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mediarecorder;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mediarecorder.DatabaseSpace;

public final class DatabaseSpaceImpl
extends DatabaseSpace
implements DSIStreamElement {
    public DatabaseSpaceImpl() {
    }

    public DatabaseSpaceImpl(long l, long l2, long l3, long l4) {
        super(l, l2, l3, l4);
    }

    public DatabaseSpaceImpl(DatabaseSpace databaseSpace) {
        super(databaseSpace.size, databaseSpace.sizeAvail, databaseSpace.maxEntries, databaseSpace.numEntries);
    }

    public short getComponentType() {
        return 28;
    }

    public short getElementType() {
        return 10;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.size = dataInputStream.readLong();
        this.sizeAvail = dataInputStream.readLong();
        this.maxEntries = dataInputStream.readLong();
        this.numEntries = dataInputStream.readLong();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.size);
        dataOutputStream.writeLong(this.sizeAvail);
        dataOutputStream.writeLong(this.maxEntries);
        dataOutputStream.writeLong(this.numEntries);
        return true;
    }
}

