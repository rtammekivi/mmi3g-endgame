// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.tmc;

import org.dsi.ifc.tmc.TmcMessageExt;
import org.dsi.ifc.base.DSIFatalException;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.tmc.DSITmcListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.tmc.TmcMessageExtImpl;

public class DSITmcListenerImpl extends DSIListenerImpl
{
    public DSITmcListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)45, 0);
    }
    
    public DSITmcListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)45, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateEventsOnRoute(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEventsOnRoute(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSITmcListener dsiTmcListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTmcListener = (DSITmcListener)iterator.next();
            try {
                if (null != dsiTmcListener && this.isSetNotification(dsiTmcListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.updateEventsOnRoute(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEventsOnRoute' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEventsOnRoute' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEventsOnRoute' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEventsOnRoute!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITmcListener dsiTmcListener2 = dsiTmcListener;
                if (null != dsiTmcListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener2.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void updateEventsTotal(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEventsTotal(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSITmcListener dsiTmcListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTmcListener = (DSITmcListener)iterator.next();
            try {
                if (null != dsiTmcListener && this.isSetNotification(dsiTmcListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.updateEventsTotal(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEventsTotal' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEventsTotal' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEventsTotal' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEventsTotal!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITmcListener dsiTmcListener2 = dsiTmcListener;
                if (null != dsiTmcListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener2.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void updateLocationTableAvailable(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLocationTableAvailable(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSITmcListener dsiTmcListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTmcListener = (DSITmcListener)iterator.next();
            try {
                if (null != dsiTmcListener && this.isSetNotification(dsiTmcListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.updateLocationTableAvailable(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLocationTableAvailable' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLocationTableAvailable' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLocationTableAvailable' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLocationTableAvailable!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITmcListener dsiTmcListener2 = dsiTmcListener;
                if (null != dsiTmcListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener2.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void updateEtcLanguage(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEtcLanguage(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITmcListener dsiTmcListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTmcListener = (DSITmcListener)iterator.next();
            try {
                if (null != dsiTmcListener && this.isSetNotification(dsiTmcListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.updateEtcLanguage(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEtcLanguage' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEtcLanguage' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEtcLanguage' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEtcLanguage!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITmcListener dsiTmcListener2 = dsiTmcListener;
                if (null != dsiTmcListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener2.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void tmcState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling tmcState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITmcListener dsiTmcListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTmcListener = (DSITmcListener)iterator.next();
            try {
                if (null != dsiTmcListener && this.isSetNotification(dsiTmcListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.tmcState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'tmcState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'tmcState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'tmcState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of tmcState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITmcListener dsiTmcListener2 = dsiTmcListener;
                if (null != dsiTmcListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener2.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void updateIsEngineeringMode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateIsEngineeringMode(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSITmcListener dsiTmcListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTmcListener = (DSITmcListener)iterator.next();
            try {
                if (null != dsiTmcListener && this.isSetNotification(dsiTmcListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.updateIsEngineeringMode(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateIsEngineeringMode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateIsEngineeringMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateIsEngineeringMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateIsEngineeringMode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITmcListener dsiTmcListener2 = dsiTmcListener;
                if (null != dsiTmcListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener2.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void updateCurrentLanguage(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCurrentLanguage(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSITmcListener dsiTmcListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTmcListener = (DSITmcListener)iterator.next();
            try {
                if (null != dsiTmcListener && this.isSetNotification(dsiTmcListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.updateCurrentLanguage(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCurrentLanguage' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCurrentLanguage' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCurrentLanguage' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCurrentLanguage!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITmcListener dsiTmcListener2 = dsiTmcListener;
                if (null != dsiTmcListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener2.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void updateIsTmcProAvailable(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateIsTmcProAvailable(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSITmcListener dsiTmcListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTmcListener = (DSITmcListener)iterator.next();
            try {
                if (null != dsiTmcListener && this.isSetNotification(dsiTmcListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.updateIsTmcProAvailable(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateIsTmcProAvailable' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateIsTmcProAvailable' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateIsTmcProAvailable' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateIsTmcProAvailable!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITmcListener dsiTmcListener2 = dsiTmcListener;
                if (null != dsiTmcListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener2.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void phonemesForTmcMsg(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling phonemesForTmcMsg(...)");
        }
        final String elementString = dsiStream.getElementString();
        final String elementString2 = dsiStream.getElementString();
        final String elementString3 = dsiStream.getElementString();
        final String elementString4 = dsiStream.getElementString();
        final String elementString5 = dsiStream.getElementString();
        DSITmcListener dsiTmcListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTmcListener = (DSITmcListener)super.listeners.get(i);
                if (null != dsiTmcListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.phonemesForTmcMsg(elementString, elementString2, elementString3, elementString4, elementString5);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'phonemesForTmcMsg' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'phonemesForTmcMsg' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'phonemesForTmcMsg' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of phonemesForTmcMsg!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void windowChange(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling windowChange(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        DSITmcListener dsiTmcListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTmcListener = (DSITmcListener)super.listeners.get(i);
                if (null != dsiTmcListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.windowChange(elementLong);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'windowChange' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'windowChange' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'windowChange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of windowChange!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void tmcWindowOne(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling tmcWindowOne(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final TmcMessageExtImpl[] array = new TmcMessageExtImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new TmcMessageExtImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final long elementLong = dsiStream.getElementLong();
        final int elementInt2 = dsiStream.getElementInt();
        DSITmcListener dsiTmcListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiTmcListener = (DSITmcListener)super.listeners.get(j);
                if (null != dsiTmcListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.tmcWindowOne(array, elementLong, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'tmcWindowOne' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'tmcWindowOne' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'tmcWindowOne' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of tmcWindowOne!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void tmcWindowTwo(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling tmcWindowTwo(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final TmcMessageExtImpl[] array = new TmcMessageExtImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new TmcMessageExtImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final long elementLong = dsiStream.getElementLong();
        final int elementInt2 = dsiStream.getElementInt();
        DSITmcListener dsiTmcListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiTmcListener = (DSITmcListener)super.listeners.get(j);
                if (null != dsiTmcListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.tmcWindowTwo(array, elementLong, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'tmcWindowTwo' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'tmcWindowTwo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'tmcWindowTwo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of tmcWindowTwo!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
    
    public void tmcWindowThree(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling tmcWindowThree(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final TmcMessageExtImpl[] array = new TmcMessageExtImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new TmcMessageExtImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final long elementLong = dsiStream.getElementLong();
        final int elementInt2 = dsiStream.getElementInt();
        DSITmcListener dsiTmcListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiTmcListener = (DSITmcListener)super.listeners.get(j);
                if (null != dsiTmcListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTmcListener.tmcWindowThree(array, elementLong, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'tmcWindowThree' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'tmcWindowThree' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'tmcWindowThree' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of tmcWindowThree!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITmcListener!", 0);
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
                    this.updateEventsOnRoute(dsiStream);
                    break;
                }
                case 2: {
                    this.updateEventsTotal(dsiStream);
                    break;
                }
                case 3: {
                    this.updateLocationTableAvailable(dsiStream);
                    break;
                }
                case 4: {
                    this.updateEtcLanguage(dsiStream);
                    break;
                }
                case 5: {
                    this.tmcState(dsiStream);
                    break;
                }
                case 6: {
                    this.updateIsEngineeringMode(dsiStream);
                    break;
                }
                case 7: {
                    this.updateCurrentLanguage(dsiStream);
                    break;
                }
                case 8: {
                    this.updateIsTmcProAvailable(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSITmc listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.phonemesForTmcMsg(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.windowChange(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.tmcWindowOne(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.tmcWindowTwo(dsiStream);
                        break;
                    }
                    case 2004: {
                        this.tmcWindowThree(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSITmc listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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
