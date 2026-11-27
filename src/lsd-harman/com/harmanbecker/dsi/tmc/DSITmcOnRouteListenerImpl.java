// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.tmc;

import org.dsi.ifc.base.DSIFatalException;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.tmc.TmcMessageExt;
import org.dsi.ifc.tmc.DSITmcOnRouteListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.tmc.TmcMessageExtImpl;

public class DSITmcOnRouteListenerImpl extends DSIListenerImpl
{
    public DSITmcOnRouteListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)27, 0);
    }
    
    public DSITmcOnRouteListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)27, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateTmcMessagesAhead(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTmcMessagesAhead(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final TmcMessageExtImpl[] array = new TmcMessageExtImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new TmcMessageExtImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final TmcMessageExtImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSITmcOnRouteListener dsiTmcOnRouteListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTmcOnRouteListener = (DSITmcOnRouteListener)iterator.next();
            try {
                if (null != dsiTmcOnRouteListener && this.isSetNotification(dsiTmcOnRouteListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcOnRouteListener.updateTmcMessagesAhead(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTmcMessagesAhead' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTmcMessagesAhead' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTmcMessagesAhead' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTmcMessagesAhead!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITmcOnRouteListener dsiTmcOnRouteListener2 = dsiTmcOnRouteListener;
                if (null != dsiTmcOnRouteListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcOnRouteListener2.asyncException(8101, "class cast exception in installed listeners of DSITmcOnRouteListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateUrgentMessages(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateUrgentMessages(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final TmcMessageExtImpl[] array = new TmcMessageExtImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new TmcMessageExtImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final TmcMessageExtImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSITmcOnRouteListener dsiTmcOnRouteListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTmcOnRouteListener = (DSITmcOnRouteListener)iterator.next();
            try {
                if (null != dsiTmcOnRouteListener && this.isSetNotification(dsiTmcOnRouteListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcOnRouteListener.updateUrgentMessages(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateUrgentMessages' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateUrgentMessages' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateUrgentMessages' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateUrgentMessages!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITmcOnRouteListener dsiTmcOnRouteListener2 = dsiTmcOnRouteListener;
                if (null != dsiTmcOnRouteListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcOnRouteListener2.asyncException(8101, "class cast exception in installed listeners of DSITmcOnRouteListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void tmcMessage(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling tmcMessage(...)");
        }
        final TmcMessageExtImpl tmcMessageExtImpl = new TmcMessageExtImpl();
        tmcMessageExtImpl.decodePayload(dsiStream);
        DSITmcOnRouteListener dsiTmcOnRouteListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTmcOnRouteListener = (DSITmcOnRouteListener)super.listeners.get(i);
                if (null != dsiTmcOnRouteListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcOnRouteListener.tmcMessage(tmcMessageExtImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'tmcMessage' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'tmcMessage' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'tmcMessage' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of tmcMessage!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITmcOnRouteListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void processNotification(final DSIStream dsiStream) throws IOException {
        if (null != dsiStream) {
            switch (dsiStream.getSubType()) {
                case 1: {
                    this.updateTmcMessagesAhead(dsiStream);
                    break;
                }
                case 2: {
                    this.updateUrgentMessages(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSITmcOnRoute listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
                    break;
                }
            }
        }
    }
    
    public void processResponse(final DSIStream dsiStream) {
        if (null != dsiStream) {
            try {
                switch (dsiStream.getSubType()) {
                    case 2000: {
                        this.tmcMessage(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSITmcOnRoute listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
                        break;
                    }
                }
            }
            catch (final DSINonFatalException ex) {
                this.ERR(8011, ex.getMessage());
            }
            catch (final DSIFatalException ex2) {
                this.ERR(8012, ex2.getMessage());
            }
            catch (final IOException ex3) {
                this.ERR(8013, ex3.getMessage());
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
