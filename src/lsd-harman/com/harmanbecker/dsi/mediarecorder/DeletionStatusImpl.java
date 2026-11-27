/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mediarecorder;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.mediarecorder.ListEntryImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mediarecorder.DeletionStatus;
import org.dsi.ifc.mediarecorder.ListEntry;

public final class DeletionStatusImpl
extends DeletionStatus
implements DSIStreamElement {
    public DeletionStatusImpl() {
    }

    public DeletionStatusImpl(ListEntry listEntry, int n) {
        super(listEntry, n);
    }

    public DeletionStatusImpl(DeletionStatus deletionStatus) {
        super(deletionStatus.entry, deletionStatus.status);
    }

    public short getComponentType() {
        return 28;
    }

    public short getElementType() {
        return 13;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        ListEntryImpl listEntryImpl = new ListEntryImpl();
        listEntryImpl.decodePayload(dataInputStream);
        this.entry = listEntryImpl;
        this.status = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.entry) {
            ListEntryImpl listEntryImpl = new ListEntryImpl(this.entry);
            listEntryImpl.encodePayload(dataOutputStream);
        } else {
            ListEntryImpl listEntryImpl = new ListEntryImpl(this.entry);
            listEntryImpl.encodePayload(dataOutputStream);
        }
        dataOutputStream.writeInt(this.status);
        return true;
    }
}

