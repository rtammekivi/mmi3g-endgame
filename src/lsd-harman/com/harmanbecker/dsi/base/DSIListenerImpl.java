/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIDiagnose;
import com.harmanbecker.dsi.base.DSILog;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIProperties;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import java.io.StringWriter;
import java.util.ArrayList;
import java.util.Hashtable;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public abstract class DSIListenerImpl
implements DSIListener {
    private final String SCOPE = "JDSI_ListenerImpl";
    private int loglevel = -1;
    protected DSIManager manager;
    protected ArrayList listeners;
    protected short componentType;
    protected int instance;
    protected String listenerClass;
    protected DSIDiagnose diagnose;
    protected long t1;
    protected long t2;
    protected long dt;
    protected Hashtable listenerPersistence = new Hashtable();

    public DSIListenerImpl(DSIManager dSIManager) {
        this((DSIManager)dSIManager, (short)0, (int)0);
    }

    public DSIListenerImpl(DSIManager dSIManager, short s, int n) {
        this.listeners = new ArrayList();
        this.componentType = s;
        this.listenerClass = org.dsi.ifc.base.DSIListener.class.getName();
        this.instance = n;
        this.diagnose = null;
        this.manager = dSIManager;
    }

    public void setListenerClass(String string) {
        this.listenerClass = string;
    }

    public void setInstanceNumber(int n) {
        this.instance = n;
    }

    public String getListenerClass() {
        return this.listenerClass;
    }

    public short getComponentType() {
        return this.componentType;
    }

    public int getInstanceNumber() {
        return this.instance;
    }

    protected long getTimeMSec() {
        return System.currentTimeMillis();
    }

    protected long getDelayMSec(long l) {
        return System.currentTimeMillis() - l;
    }

    public String getInfo() {
        String name = this.getClass().getName();
        if (null != name) {
            name = name.substring(name.lastIndexOf(".") + 1);
        }
        else {
            name = "DSIListenerImpl";
        }
        final StringWriter stringWriter = new StringWriter();
        stringWriter.write(name);
        stringWriter.write("[");
        stringWriter.write("ct:");
        stringWriter.write(String.valueOf(this.componentType));
        stringWriter.write("/");
        if (null != this.listeners) {
            stringWriter.write("lst:");
            stringWriter.write(String.valueOf(this.listeners.size()));
        }
        else {
            stringWriter.write("lst:0");
        }
        stringWriter.write("]");
        return stringWriter.toString();
    }

    public void setDiagnose(DSIDiagnose dSIDiagnose) {
        this.diagnose = dSIDiagnose;
    }

    public synchronized void asyncException(int n, String string, int n2) {
        DSIListener dSIListener;
        int n3 = 0;
        while (n3 < this.listeners.size()) {
            dSIListener = (DSIListener)this.listeners.get((int)n3);
            try {
                if (DSILog.checkLogLevelDebug((int)this.getLogLevel())) {
                    DSILog.getInstance().DEBUG((String)("calling asyncException(" + n + ",'" + string + "'," + n2 + ") in listener '" + dSIListener.getClass().getName() + "'"));
                }
                try {
                    dSIListener.asyncException((int)n, (String)string, (int)n2);
                }
                catch (Throwable throwable) {
                    DSILog.getInstance().ERROR((String)("error in HMI listener implementation of asyncException! (" + throwable.getMessage() + ")"));
                }
            }
            catch (NullPointerException nullPointerException) {
                // empty catch block
            }
            ++n3;
        }
    }

    public abstract void processNotification(DSIStream var1) throws IOException;

    public abstract void processResponse(DSIStream var1);

    protected int getLogLevel() {
        if (this.loglevel == -1) {
            this.loglevel = DSIProperties.getLogLevel();
        }
        return this.loglevel;
    }

    protected boolean isDebugLevel() {
        return 3 == this.getLogLevel();
    }

    public boolean processStream(DSIStream dSIStream) throws IOException {
        boolean bl = false;
        if (null == dSIStream) {
            DSILog.getInstance().ERROR("failed processing received stream - stream is null!");
            return false;
        }
        if (null == this.listeners || 0 >= this.listeners.size()) {
            if (DSILog.checkLogLevelWarning(this.getLogLevel())) {
                DSILog.getInstance().WARNING("failed processing received stream(" + dSIStream.getComponentType() + ") - no external listeners available!");
            }
            return false;
        }
        if (4 == dSIStream.getProcessType() && -26224 == dSIStream.getSubType()) {
            int n = dSIStream.getElementInt();
            String string = dSIStream.getElementString();
            int n2 = dSIStream.getElementInt();
            this.asyncException(n, string, n2);
            return true;
        }
        switch (dSIStream.getProcessType()) {
            case 2: {
                this.processNotification(dSIStream);
                bl = true;
                break;
            }
            case 4: {
                this.processResponse(dSIStream);
                bl = true;
                break;
            }
            default: {
                DSILog.getInstance().ERROR("failed processing received stream - unknown / forbidden process type '" + dSIStream.getProcessType() + "'!");
            }
        }
        return bl;
    }

    public synchronized void addListener(DSIListener dSIListener) throws DSINonFatalException {
        if (null == dSIListener) {
            throw new DSINonFatalException((String)"failed adding listener - listener is null!");
        }
        if (null == this.listeners) {
            this.listeners = new ArrayList();
        }
        this.listeners.add((Object)dSIListener);
    }

    public synchronized void removeListener(final DSIListener dsiListener) throws DSINonFatalException {
        if (null == dsiListener) {
            throw new DSINonFatalException("failed removing external listener - listener is null!");
        }
        for (int i = 0; i < this.listeners.size(); ++i) {
            if (dsiListener == this.listeners.get(i)) {
                this.listeners.remove(i);
                break;
            }
        }
    }

    protected void ERR(int n, String string) {
        this.asyncException((int)n, (String)string, (int)0);
    }

    private short[] getAttributesByListener(DSIListener dSIListener) {
        short[] sArray = null;
        try {
            ArrayList arrayList = (ArrayList)this.listenerPersistence.get((Object)dSIListener);
            if (null != arrayList) {
                sArray = new short[arrayList.size()];
                int n = 0;
                while (n < arrayList.size()) {
                    sArray[n] = ((Short)arrayList.get((int)n)).shortValue();
                    ++n;
                }
            }
        }
        catch (NullPointerException nullPointerException) {
            DSILog.getInstance().ERROR((String)"failed getting attributes by listener-no persistence or no listener isgiven!");
        }
        return sArray;
    }

    public short[] addAttributes(DSIListener dSIListener, short[] sArray) {
        short[] sArray2 = null;
        if (null == this.listenerPersistence) {
            this.listenerPersistence = new Hashtable();
        }
        short[] sArray3 = this.getAttributesByListener((DSIListener)dSIListener);
        ArrayList arrayList = new ArrayList();
        ArrayList arrayList2 = new ArrayList();
        int n;
        if (null != sArray3) {
            for (n = 0; n < sArray3.length; ++n) {
                arrayList.add((Object)new Short((short)sArray3[n]));
            }
        }
        if (null != sArray) {
            for (n = 0; n < sArray.length; ++n) {
                if (false == this.isSetNotification((DSIListener)dSIListener, (short)sArray[n])) {
                    arrayList.add((Object)new Short((short)sArray[n]));
                    arrayList2.add((Object)new Short((short)sArray[n]));
                }
            }
        }
        this.setListenerPersistence((DSIListener)dSIListener, (ArrayList)arrayList);
        sArray2 = new short[arrayList2.size()];
        n = 0;
        while (n < arrayList2.size()) {
            sArray2[n] = ((Short)arrayList2.get((int)n)).shortValue();
            ++n;
        }
        return sArray2;
    }

    private ArrayList getListenerPersistence(DSIListener dSIListener) {
        ArrayList arrayList = null;
        try {
            arrayList = (ArrayList)this.listenerPersistence.get((Object)dSIListener);
        }
        catch (NullPointerException nullPointerException) {
            DSILog.getInstance().ERROR((String)"failed getting listener persistence by listener : nolistener is given or no global persistence available!");
        }
        return arrayList;
    }

    private void setListenerPersistence(DSIListener dSIListener, ArrayList arrayList) {
        if (null == dSIListener) {
            return;
        }
        if (null == this.listenerPersistence) {
            this.listenerPersistence = new Hashtable();
        }
        this.getListenerPersistence((DSIListener)dSIListener);
        this.listenerPersistence.put((Object)dSIListener, (Object)arrayList);
        this.getListenerPersistence((DSIListener)dSIListener);
    }

    public short[] removeAttributes(DSIListener dSIListener, short[] sArray) {
        short[] sArray2 = null;
        if (null != this.listenerPersistence) {
            short[] sArray3 = this.getAttributesByListener((DSIListener)dSIListener);
            if (null != sArray3) {
                ArrayList arrayList = new ArrayList();
                boolean bl = false;
                for (int n = 0; n < sArray3.length; ++n) {
                    bl = true;
                    for (int i = 0; i < sArray.length; ++i) {
                        if (sArray3[n] == sArray[i]) {
                            bl = false;
                            break;
                        }
                    }
                    if (bl) {
                        arrayList.add((Object)new Short((short)sArray3[n]));
                    }
                }
                this.setListenerPersistence((DSIListener)dSIListener, (ArrayList)arrayList);
            }
        }
        return sArray2;
    }

    public boolean isSetNotification(final DSIListener dsiListener, final short n) {
        boolean b = false;
        if (dsiListener != null) {
            final short[] attributesByListener = this.getAttributesByListener(dsiListener);
            if (null != attributesByListener) {
                for (int i = 0; i < attributesByListener.length; ++i) {
                    if (attributesByListener[i] == n) {
                        b = true;
                        break;
                    }
                }
            }
        }
        return b;
    }

    protected void ERR(String string) {
        DSILog.getInstance().write((int)1, (String)"JDSI_ListenerImpl", (String)string);
    }

    protected void ERR(String string, Throwable throwable) {
        DSILog.getInstance().write((int)1, (String)"JDSI_ListenerImpl", (String)(string + " - " + throwable.getMessage()));
    }

    protected void WARNING(String string) {
        DSILog.getInstance().write((int)2, (String)"JDSI_ListenerImpl", (String)string);
    }

    protected void DBG(String string) {
        DSILog.getInstance().write((int)4, (String)"JDSI_ListenerImpl", (String)string);
    }

    protected void INFO(String string) {
        DSILog.getInstance().write((int)3, (String)"JDSI_ListenerImpl", (String)string);
    }

}

