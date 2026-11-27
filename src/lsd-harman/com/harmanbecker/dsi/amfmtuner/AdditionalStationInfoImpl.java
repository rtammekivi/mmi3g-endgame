/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.amfmtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.amfmtuner.AdditionalStationInfo;

public final class AdditionalStationInfoImpl
extends AdditionalStationInfo
implements DSIStreamElement {
    public AdditionalStationInfoImpl() {
    }

    public AdditionalStationInfoImpl(boolean bl, boolean bl2, short s, short s2, short s3, String string, String string2, String string3, String string4) {
        super(bl, bl2, s, s2, s3, string, string2, string3, string4);
    }

    public AdditionalStationInfoImpl(AdditionalStationInfo additionalStationInfo) {
        super(additionalStationInfo.digitalAudioPlaying, additionalStationInfo.digitalAudioAvailable, additionalStationInfo.programPlaying, additionalStationInfo.programsAvailable, additionalStationInfo.digitalQuality, additionalStationInfo.stationName, additionalStationInfo.artistName, additionalStationInfo.albumTitle, additionalStationInfo.songTitle);
    }

    public short getComponentType() {
        return 3;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.digitalAudioPlaying = dataInputStream.readBoolean();
        this.digitalAudioAvailable = dataInputStream.readBoolean();
        this.programPlaying = dataInputStream.readShort();
        this.programsAvailable = dataInputStream.readShort();
        this.digitalQuality = dataInputStream.readShort();
        try {
            this.stationName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.stationName = "Invalid String";
        }
        try {
            this.artistName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.artistName = "Invalid String";
        }
        try {
            this.albumTitle = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.albumTitle = "Invalid String";
        }
        try {
            this.songTitle = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.songTitle = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.digitalAudioPlaying);
        dataOutputStream.writeBoolean(this.digitalAudioAvailable);
        dataOutputStream.writeShort(this.programPlaying);
        dataOutputStream.writeShort(this.programsAvailable);
        dataOutputStream.writeShort(this.digitalQuality);
        if (null != this.stationName) {
            dataOutputStream.writeUTF(this.stationName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.artistName) {
            dataOutputStream.writeUTF(this.artistName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.albumTitle) {
            dataOutputStream.writeUTF(this.albumTitle);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.songTitle) {
            dataOutputStream.writeUTF(this.songTitle);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

