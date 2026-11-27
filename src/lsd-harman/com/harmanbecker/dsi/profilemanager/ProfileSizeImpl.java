/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.profilemanager;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.profilemanager.ProfileSize;

public final class ProfileSizeImpl
extends ProfileSize
implements DSIStreamElement {
    public ProfileSizeImpl() {
    }

    public ProfileSizeImpl(long l, long l2) {
        super(l, l2);
    }

    public ProfileSizeImpl(ProfileSize profileSize) {
        super(profileSize.num, profileSize.size);
    }

    public short getComponentType() {
        return 42;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.num = dataInputStream.readLong();
        this.size = dataInputStream.readLong();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.num);
        dataOutputStream.writeLong(this.size);
        return true;
    }
}

