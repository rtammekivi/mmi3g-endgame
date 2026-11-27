/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.displaymanagement;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.displaymanagement.DisplayContext;

public final class DisplayContextImpl
extends DisplayContext
implements DSIStreamElement {
    public DisplayContextImpl() {
    }

    public DisplayContextImpl(int n, int[] nArray) {
        super(n, nArray);
    }

    public DisplayContextImpl(DisplayContext displayContext) {
        super(displayContext.id, displayContext.displayableList);
    }

    public short getComponentType() {
        return 24;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.id = dataInputStream.readInt();
        int n = dataInputStream.readInt();
        this.displayableList = new int[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                this.displayableList[i] = dataInputStream.readInt();
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.id);
        if (null != this.displayableList) {
            dataOutputStream.writeInt(this.displayableList.length);
            for (int i = 0; i < this.displayableList.length; ++i) {
                dataOutputStream.writeInt(this.displayableList[i]);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

