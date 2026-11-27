/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.media;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.media.AudioStream;

public final class AudioStreamImpl
extends AudioStream
implements DSIStreamElement {
    public AudioStreamImpl() {
    }

    public AudioStreamImpl(int n, int n2, int n3, int n4, int n5) {
        super(n, n2, n3, n4, n5);
    }

    public AudioStreamImpl(AudioStream audioStream) {
        super(audioStream.languageCode, audioStream.numChannels, audioStream.audioCoding, audioStream.samplingRate, audioStream.audioLanguageExtension);
    }

    public short getComponentType() {
        return 55;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.languageCode = dataInputStream.readInt();
        this.numChannels = dataInputStream.readInt();
        this.audioCoding = dataInputStream.readInt();
        this.samplingRate = dataInputStream.readInt();
        this.audioLanguageExtension = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.languageCode);
        dataOutputStream.writeInt(this.numChannels);
        dataOutputStream.writeInt(this.audioCoding);
        dataOutputStream.writeInt(this.samplingRate);
        dataOutputStream.writeInt(this.audioLanguageExtension);
        return true;
    }
}

