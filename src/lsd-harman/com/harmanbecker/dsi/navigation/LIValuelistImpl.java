/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.navigation.LIValuelistelementImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LIValuelistelement;

public final class LIValuelistImpl
extends LIValuelist
implements DSIStreamElement {
    public LIValuelistImpl() {
    }

    public LIValuelistImpl(LIValuelistelement[] lIValuelistelementArray, boolean bl, boolean bl2) {
        super(lIValuelistelementArray, bl, bl2);
    }

    public LIValuelistImpl(LIValuelist lIValuelist) {
        super(lIValuelist.list, lIValuelist.hasNextPage, lIValuelist.hasPrevPage);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 29;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        int n = dataInputStream.readInt();
        this.list = new LIValuelistelement[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                LIValuelistelementImpl lIValuelistelementImpl = new LIValuelistelementImpl();
                lIValuelistelementImpl.decodePayload(dataInputStream);
                this.list[i] = lIValuelistelementImpl;
            }
        }
        this.hasNextPage = dataInputStream.readBoolean();
        this.hasPrevPage = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.list) {
            dataOutputStream.writeInt(this.list.length);
            for (int i = 0; i < this.list.length; ++i) {
                LIValuelistelementImpl lIValuelistelementImpl = new LIValuelistelementImpl(this.list[i]);
                lIValuelistelementImpl.encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        dataOutputStream.writeBoolean(this.hasNextPage);
        dataOutputStream.writeBoolean(this.hasPrevPage);
        return true;
    }
}

