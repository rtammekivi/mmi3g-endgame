/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.calllists;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.calllists.ListEntry;

public final class ListEntryImpl
extends ListEntry
implements DSIStreamElement {
    public ListEntryImpl() {
    }

    public ListEntryImpl(long l, String string, String string2, long l2, short s, short s2, short s3, short s4, short s5, short s6) {
        super(l, string, string2, l2, s, s2, s3, s4, s5, s6);
    }

    public ListEntryImpl(ListEntry listEntry) {
        super(listEntry.clEntryID, listEntry.clNumber, listEntry.clName, listEntry.clEntryType, listEntry.clYear, listEntry.clMonth, listEntry.clDay, listEntry.clHour, listEntry.clMinute, listEntry.clSecond);
    }

    public short getComponentType() {
        return 36;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.clEntryID = dataInputStream.readLong();
        try {
            this.clNumber = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.clNumber = "Invalid String";
        }
        try {
            this.clName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.clName = "Invalid String";
        }
        this.clEntryType = dataInputStream.readLong();
        this.clYear = dataInputStream.readShort();
        this.clMonth = dataInputStream.readShort();
        this.clDay = dataInputStream.readShort();
        this.clHour = dataInputStream.readShort();
        this.clMinute = dataInputStream.readShort();
        this.clSecond = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.clEntryID);
        if (null != this.clNumber) {
            dataOutputStream.writeUTF(this.clNumber);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.clName) {
            dataOutputStream.writeUTF(this.clName);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeLong(this.clEntryType);
        dataOutputStream.writeShort(this.clYear);
        dataOutputStream.writeShort(this.clMonth);
        dataOutputStream.writeShort(this.clDay);
        dataOutputStream.writeShort(this.clHour);
        dataOutputStream.writeShort(this.clMinute);
        dataOutputStream.writeShort(this.clSecond);
        return true;
    }
}

