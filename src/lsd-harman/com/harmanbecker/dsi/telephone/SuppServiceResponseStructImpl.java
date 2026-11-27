/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.telephone.CFData2Impl;
import com.harmanbecker.dsi.telephone.CWResultImpl;
import com.harmanbecker.dsi.telephone.FACData2Impl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.CFData2;
import org.dsi.ifc.telephone.CWResult;
import org.dsi.ifc.telephone.FACData2;
import org.dsi.ifc.telephone.SuppServiceResponseStruct;

public final class SuppServiceResponseStructImpl
extends SuppServiceResponseStruct
implements DSIStreamElement {
    public SuppServiceResponseStructImpl() {
    }

    public SuppServiceResponseStructImpl(CWResult[] cWResultArray, CFData2[] cFData2Array, FACData2[] fACData2Array, int n, int n2, int n3, String string) {
        super(cWResultArray, cFData2Array, fACData2Array, n, n2, n3, string);
    }

    public SuppServiceResponseStructImpl(SuppServiceResponseStruct suppServiceResponseStruct) {
        super(suppServiceResponseStruct.telCWResult, suppServiceResponseStruct.telCFData2, suppServiceResponseStruct.telFACData2, suppServiceResponseStruct.telCLIRState, suppServiceResponseStruct.telCLIRNWState, suppServiceResponseStruct.telServiceStat, suppServiceResponseStruct.telResponseText);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(final DataInputStream dataInputStream) throws IOException {
        final int int1 = dataInputStream.readInt();
        super.telCWResult = new CWResult[int1];
        if (0 < int1) {
            for (int i = 0; i < int1; ++i) {
                final CWResultImpl cwResultImpl = new CWResultImpl();
                cwResultImpl.decodePayload(dataInputStream);
                super.telCWResult[i] = cwResultImpl;
            }
        }
        final int int2 = dataInputStream.readInt();
        super.telCFData2 = new CFData2[int2];
        if (0 < int2) {
            for (int j = 0; j < int2; ++j) {
                final CFData2Impl cfData2Impl = new CFData2Impl();
                cfData2Impl.decodePayload(dataInputStream);
                super.telCFData2[j] = cfData2Impl;
            }
        }
        final int int3 = dataInputStream.readInt();
        super.telFACData2 = new FACData2[int3];
        if (0 < int3) {
            for (int k = 0; k < int3; ++k) {
                final FACData2Impl facData2Impl = new FACData2Impl();
                facData2Impl.decodePayload(dataInputStream);
                super.telFACData2[k] = facData2Impl;
            }
        }
        super.telCLIRState = dataInputStream.readInt();
        super.telCLIRNWState = dataInputStream.readInt();
        super.telServiceStat = dataInputStream.readInt();
        try {
            super.telResponseText = dataInputStream.readUTF();
        }
        catch (final Exception ex) {
            super.telResponseText = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.telCWResult) {
            dataOutputStream.writeInt(this.telCWResult.length);
            for (int n = 0; n < this.telCWResult.length; ++n) {
                CWResultImpl dSIStreamElement;
                (dSIStreamElement = new CWResultImpl(this.telCWResult[n])).encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        if (null != this.telCFData2) {
            dataOutputStream.writeInt(this.telCFData2.length);
            for (int n = 0; n < this.telCFData2.length; ++n) {
                CFData2Impl dSIStreamElement;
                (dSIStreamElement = new CFData2Impl(this.telCFData2[n])).encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        if (null != this.telFACData2) {
            dataOutputStream.writeInt(this.telFACData2.length);
            for (int n = 0; n < this.telFACData2.length; ++n) {
                FACData2Impl dSIStreamElement;
                (dSIStreamElement = new FACData2Impl(this.telFACData2[n])).encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        dataOutputStream.writeInt(this.telCLIRState);
        dataOutputStream.writeInt(this.telCLIRNWState);
        dataOutputStream.writeInt(this.telServiceStat);
        if (null != this.telResponseText) {
            dataOutputStream.writeUTF(this.telResponseText);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

