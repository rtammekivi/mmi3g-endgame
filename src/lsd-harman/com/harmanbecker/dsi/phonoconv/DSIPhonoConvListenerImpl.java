/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.phonoconv;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.phonoconv.DSIPhonoConvListener;

public class DSIPhonoConvListenerImpl
extends DSIListenerImpl {
    public DSIPhonoConvListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)63, 0);
    }

    public DSIPhonoConvListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)63, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void kanjiToPinYinResult(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling kanjiToPinYinResult(...)");
        }
        String string = dSIStream.getElementString();
        String string2 = dSIStream.getElementString();
        String string3 = dSIStream.getElementString();
        String string4 = dSIStream.getElementString();
        DSIPhonoConvListener dSIPhonoConvListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPhonoConvListener = (DSIPhonoConvListener)this.listeners.get(i);
                if (null != dSIPhonoConvListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPhonoConvListener.kanjiToPinYinResult(string, string2, string3, string4);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'kanjiToPinYinResult' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'kanjiToPinYinResult' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'kanjiToPinYinResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of kanjiToPinYinResult!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPhonoConvListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void processNotification(DSIStream dSIStream) throws IOException {
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.kanjiToPinYinResult(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIPhonoConv listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
                        break;
                    }
                }
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.ERR(8011, dSINonFatalException.getMessage());
            }
            catch (DSIFatalException dSIFatalException) {
                this.ERR(8012, dSIFatalException.getMessage());
            }
            catch (IOException iOException) {
                this.ERR(8013, iOException.getMessage());
            }
        }
    }

    public boolean processStream(DSIStream dSIStream) throws IOException {
        if (this.componentType != dSIStream.getComponentType()) {
            return false;
        }
        if (this.instance != dSIStream.getInstanceNumber()) {
            return false;
        }
        return super.processStream(dSIStream);
    }
}

