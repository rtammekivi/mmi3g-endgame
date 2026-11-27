/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.dabtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.dabtuner.AudioStatus;

public final class AudioStatusImpl
extends AudioStatus
implements DSIStreamElement {
    public AudioStatusImpl() {
    }

    public AudioStatusImpl(long l, int n, int n2, int n3, int n4, int n5, long l2, int n6, int n7, int n8) {
        super(l, n, n2, n3, n4, n5, l2, n6, n7, n8);
    }

    public AudioStatusImpl(AudioStatus audioStatus) {
        super(audioStatus.SID, audioStatus.SCIDI, audioStatus.DRCStatus, audioStatus.MusicSpeech, audioStatus.AudioMode, audioStatus.DecodingAlgorithm, audioStatus.AudioBitrate, audioStatus.OriginalStatus, audioStatus.CopyrightStatus, audioStatus.SamplingRate);
    }

    public short getComponentType() {
        return 43;
    }

    public short getElementType() {
        return 13;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.SID = dataInputStream.readLong();
        this.SCIDI = dataInputStream.readInt();
        this.DRCStatus = dataInputStream.readInt();
        this.MusicSpeech = dataInputStream.readInt();
        this.AudioMode = dataInputStream.readInt();
        this.DecodingAlgorithm = dataInputStream.readInt();
        this.AudioBitrate = dataInputStream.readLong();
        this.OriginalStatus = dataInputStream.readInt();
        this.CopyrightStatus = dataInputStream.readInt();
        this.SamplingRate = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.SID);
        dataOutputStream.writeInt(this.SCIDI);
        dataOutputStream.writeInt(this.DRCStatus);
        dataOutputStream.writeInt(this.MusicSpeech);
        dataOutputStream.writeInt(this.AudioMode);
        dataOutputStream.writeInt(this.DecodingAlgorithm);
        dataOutputStream.writeLong(this.AudioBitrate);
        dataOutputStream.writeInt(this.OriginalStatus);
        dataOutputStream.writeInt(this.CopyrightStatus);
        dataOutputStream.writeInt(this.SamplingRate);
        return true;
    }
}

