/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mediarecorder;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mediarecorder.ListEntry;

public final class ListEntryImpl
extends ListEntry
implements DSIStreamElement {
    public ListEntryImpl() {
    }

    public ListEntryImpl(long l, String string, String string2, int n, int n2, int n3) {
        super(l, string, string2, n, n2, n3);
    }

    public ListEntryImpl(ListEntry listEntry) {
        super(listEntry.entryID, listEntry.filename, listEntry.title, listEntry.contentType, listEntry.secLength, listEntry.flags);
    }

    public short getComponentType() {
        return 28;
    }

    public short getElementType() {
        return 7;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.entryID = dataInputStream.readLong();
        try {
            this.filename = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.filename = "Invalid String";
        }
        try {
            this.title = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.title = "Invalid String";
        }
        this.contentType = dataInputStream.readInt();
        this.secLength = dataInputStream.readInt();
        this.flags = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.entryID);
        if (null != this.filename) {
            dataOutputStream.writeUTF(this.filename);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.title) {
            dataOutputStream.writeUTF(this.title);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.contentType);
        dataOutputStream.writeInt(this.secLength);
        dataOutputStream.writeInt(this.flags);
        return true;
    }
}

