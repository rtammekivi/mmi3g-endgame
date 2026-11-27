/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sound;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sound.SoundSetListInfo;

public final class SoundSetListInfoImpl
extends SoundSetListInfo
implements DSIStreamElement {
    public SoundSetListInfoImpl() {
    }

    public SoundSetListInfoImpl(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8, boolean bl9, boolean bl10, boolean bl11, boolean bl12) {
        super(bl, bl2, bl3, bl4, bl5, bl6, bl7, bl8, bl9, bl10, bl11, bl12);
    }

    public SoundSetListInfoImpl(SoundSetListInfo soundSetListInfo) {
        super(soundSetListInfo.Normal, soundSetListInfo.Front, soundSetListInfo.Rear, soundSetListInfo.SurroundFront, soundSetListInfo.SurroundRear, soundSetListInfo.All, soundSetListInfo.Symmetric, soundSetListInfo.Driver, soundSetListInfo.ShowRoomMode, soundSetListInfo.SurroundNormal, soundSetListInfo.SurroundDriver, soundSetListInfo.SurroundAll);
    }

    public short getComponentType() {
        return 7;
    }

    public short getElementType() {
        return 15;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.Normal = dataInputStream.readBoolean();
        this.Front = dataInputStream.readBoolean();
        this.Rear = dataInputStream.readBoolean();
        this.SurroundFront = dataInputStream.readBoolean();
        this.SurroundRear = dataInputStream.readBoolean();
        this.All = dataInputStream.readBoolean();
        this.Symmetric = dataInputStream.readBoolean();
        this.Driver = dataInputStream.readBoolean();
        this.ShowRoomMode = dataInputStream.readBoolean();
        this.SurroundNormal = dataInputStream.readBoolean();
        this.SurroundDriver = dataInputStream.readBoolean();
        this.SurroundAll = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.Normal);
        dataOutputStream.writeBoolean(this.Front);
        dataOutputStream.writeBoolean(this.Rear);
        dataOutputStream.writeBoolean(this.SurroundFront);
        dataOutputStream.writeBoolean(this.SurroundRear);
        dataOutputStream.writeBoolean(this.All);
        dataOutputStream.writeBoolean(this.Symmetric);
        dataOutputStream.writeBoolean(this.Driver);
        dataOutputStream.writeBoolean(this.ShowRoomMode);
        dataOutputStream.writeBoolean(this.SurroundNormal);
        dataOutputStream.writeBoolean(this.SurroundDriver);
        dataOutputStream.writeBoolean(this.SurroundAll);
        return true;
    }
}

