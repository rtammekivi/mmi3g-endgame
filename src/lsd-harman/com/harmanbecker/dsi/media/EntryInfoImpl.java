/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.media;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.media.EntryInfo;

public final class EntryInfoImpl
extends EntryInfo
implements DSIStreamElement {
    public EntryInfoImpl() {
    }

    public EntryInfoImpl(long l, String string, int n, String string2, long l2, long l3, String string3, String string4, String string5, String string6, String string7, long l4, long l5, long l6, int n2) {
        super(l, string, n, string2, l2, l3, string3, string4, string5, string6, string7, l4, l5, l6, n2);
    }

    public EntryInfoImpl(EntryInfo entryInfo) {
        super(entryInfo.entryID, entryInfo.filename, entryInfo.contentType, entryInfo.title, entryInfo.trackNo, entryInfo.numTracks, entryInfo.album, entryInfo.artist, entryInfo.genre, entryInfo.year, entryInfo.comments, entryInfo.playtime, entryInfo.avgBitrate, entryInfo.samplingrate, entryInfo.rating);
    }

    public short getComponentType() {
        return 55;
    }

    public short getElementType() {
        return 14;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.entryID = dataInputStream.readLong();
        try {
            this.filename = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.filename = "Invalid String";
        }
        this.contentType = dataInputStream.readInt();
        try {
            this.title = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.title = "Invalid String";
        }
        this.trackNo = dataInputStream.readLong();
        this.numTracks = dataInputStream.readLong();
        try {
            this.album = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.album = "Invalid String";
        }
        try {
            this.artist = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.artist = "Invalid String";
        }
        try {
            this.genre = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.genre = "Invalid String";
        }
        try {
            this.year = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.year = "Invalid String";
        }
        try {
            this.comments = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.comments = "Invalid String";
        }
        this.playtime = dataInputStream.readLong();
        this.avgBitrate = dataInputStream.readLong();
        this.samplingrate = dataInputStream.readLong();
        this.rating = dataInputStream.readInt();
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
        dataOutputStream.writeInt(this.contentType);
        if (null != this.title) {
            dataOutputStream.writeUTF(this.title);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeLong(this.trackNo);
        dataOutputStream.writeLong(this.numTracks);
        if (null != this.album) {
            dataOutputStream.writeUTF(this.album);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.artist) {
            dataOutputStream.writeUTF(this.artist);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.genre) {
            dataOutputStream.writeUTF(this.genre);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.year) {
            dataOutputStream.writeUTF(this.year);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.comments) {
            dataOutputStream.writeUTF(this.comments);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeLong(this.playtime);
        dataOutputStream.writeLong(this.avgBitrate);
        dataOutputStream.writeLong(this.samplingrate);
        dataOutputStream.writeInt(this.rating);
        return true;
    }
}

