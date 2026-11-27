/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.obexauthentication;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.obexauthentication.DSIObexAuthenticationListener;

public class DSIObexAuthenticationListenerImpl
extends DSIListenerImpl {
    public DSIObexAuthenticationListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)62, 0);
    }

    public DSIObexAuthenticationListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)62, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void authenticationRequired(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling authenticationRequired(...)");
        }
        String string = dSIStream.getElementString();
        boolean bl = dSIStream.getElementBoolean();
        String string2 = dSIStream.getElementString();
        DSIObexAuthenticationListener dSIObexAuthenticationListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIObexAuthenticationListener = (DSIObexAuthenticationListener)this.listeners.get(i);
                if (null != dSIObexAuthenticationListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIObexAuthenticationListener.authenticationRequired(string, bl, string2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'authenticationRequired' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'authenticationRequired' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'authenticationRequired' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of authenticationRequired!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIObexAuthenticationListener!", 0);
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

    public void indAuthentication(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling indAuthentication(...)");
        }
        boolean bl = dSIStream.getElementBoolean();
        DSIObexAuthenticationListener dSIObexAuthenticationListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIObexAuthenticationListener = (DSIObexAuthenticationListener)this.listeners.get(i);
                if (null != dSIObexAuthenticationListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIObexAuthenticationListener.indAuthentication(bl);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'indAuthentication' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'indAuthentication' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'indAuthentication' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of indAuthentication!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIObexAuthenticationListener!", 0);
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
                        this.authenticationRequired(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.indAuthentication(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIObexAuthentication listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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

