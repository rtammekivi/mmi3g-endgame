/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIElementBase;
import com.harmanbecker.dsi.base.DSILog;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.base.Helpers;
import java.io.ByteArrayOutputStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.util.ArrayList;

public class DSIElementBaseImpl
extends DSIElementBase
implements DSIStreamElement {
    public DSIElementBaseImpl() {
        this((short)-1, null);
    }

    public DSIElementBaseImpl(short s) {
        this((short)s, null);
    }

    public DSIElementBaseImpl(short s, Object object) {
        this.init((short)s, (Object)object);
    }

    public short getComponentType() {
        return -1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) {
        DSILog.getInstance().ERROR((String)"potential unused code in DSIElementBaseImpl was executed (0x0100)!");
        return false;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DSILog.getInstance().ERROR((String)"potential unused code in DSIElementBaseImpl was executed (0x0101)!");
        return false;
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) {
        try {
            if (null == this.getSimpleElement()) {
                Helpers.DBG_MSG((String)"failed encoding element payload - simple element not set!");
                return false;
            }
            ArrayList arrayList = null;
            if (-1 == this.getComponentType()) {
                switch (this.getElementType()) {
                    case 9: {
                        dataOutputStream.writeBoolean((boolean)((Boolean)this.getSimpleElement()).booleanValue());
                        break;
                    }
                    case 2: {
                        dataOutputStream.writeByte((int)((Byte)this.getSimpleElement()).byteValue());
                        break;
                    }
                    case 11: {
                        dataOutputStream.writeChar((int)((Byte)this.getSimpleElement()).byteValue());
                        break;
                    }
                    case 13: {
                        dataOutputStream.writeDouble((double)((Double)this.getSimpleElement()).doubleValue());
                        break;
                    }
                    case 12: {
                        dataOutputStream.writeFloat((float)((Float)this.getSimpleElement()).floatValue());
                        break;
                    }
                    case 6: {
                        dataOutputStream.writeInt((int)((Integer)this.getSimpleElement()).intValue());
                        break;
                    }
                    case 8: {
                        dataOutputStream.writeLong((long)((Long)this.getSimpleElement()).longValue());
                        break;
                    }
                    case 4: {
                        dataOutputStream.writeShort((int)((Short)this.getSimpleElement()).shortValue());
                        break;
                    }
                    case 10: {
                        if (this.getSimpleElement() instanceof String) {
                            String string = (String)this.getSimpleElement();
                            dataOutputStream.writeUTF((String)(null != string ? string : ""));
                            break;
                        }
                        Helpers.DBG_MSG((String)("failed encoding string element payload - simple element is not class 'java.lang.String' but of class '" + this.getSimpleElement().getClass().getName() + "'"));
                        return false;
                    }
                    case 81:
                        byte[] byArray = ((ByteArrayOutputStream)this.getSimpleElement()).toByteArray();
                        dataOutputStream.writeInt((int)byArray.length);
                        dataOutputStream.write(byArray);
                        break;
                    case 82: {
                        arrayList = (ArrayList)this.getSimpleElement();
                        dataOutputStream.writeInt((int)arrayList.size());
                        for (int i = 0; i < arrayList.size(); ++i) {
                            dataOutputStream.writeShort((int)((Short)arrayList.get((int)i)).shortValue());
                        }
                        break;
                    }
                    case 83: {
                        arrayList = (ArrayList)this.getSimpleElement();
                        dataOutputStream.writeInt((int)arrayList.size());
                        for (int i = 0; i < arrayList.size(); ++i) {
                            dataOutputStream.writeInt((int)((Integer)arrayList.get((int)i)).intValue());
                        }
                        break;
                    }
                    case 84: {
                        arrayList = (ArrayList)this.getSimpleElement();
                        dataOutputStream.writeInt((int)arrayList.size());
                        for (int i = 0; i < arrayList.size(); ++i) {
                            dataOutputStream.writeLong((long)((Long)arrayList.get((int)i)).longValue());
                        }
                        break;
                    }
                    case 85: {
                        arrayList = (ArrayList)this.getSimpleElement();
                        dataOutputStream.writeInt((int)arrayList.size());
                        for (int i = 0; i < arrayList.size(); ++i) {
                            dataOutputStream.writeDouble((double)((Double)arrayList.get((int)i)).doubleValue());
                        }
                        break;
                    }
                    case 86: {
                        arrayList = (ArrayList)this.getSimpleElement();
                        dataOutputStream.writeInt((int)arrayList.size());
                        for (int i = 0; i < arrayList.size(); ++i) {
                            dataOutputStream.writeFloat((float)((Float)arrayList.get((int)i)).floatValue());
                        }
                        break;
                    }
                    case 87: {
                        arrayList = (ArrayList)this.getSimpleElement();
                        dataOutputStream.writeInt((int)arrayList.size());
                        for (int i = 0; i < arrayList.size(); ++i) {
                            dataOutputStream.writeUTF((String)arrayList.get((int)i));
                        }
                        break;
                    }
                    default: {
                        Helpers.DBG_MSG((String)("failed encoding element payload - unknown element type " + String.valueOf((int)this.getElementType())));
                        return false;
                    }
                }
            }
        }
        catch (IOException iOException) {
            Helpers.DBG_MSG((String)("IOException : encoding element payload failed - " + iOException.getMessage()));
            return false;
        }
        return true;
    }
}

