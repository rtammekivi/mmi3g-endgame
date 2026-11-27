// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.sms;

import org.dsi.ifc.sms.SMStatusReportData;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.sms.SMData;
import org.dsi.ifc.sms.SMListEntry;
import org.dsi.ifc.sms.SMStorage;
import org.dsi.ifc.sms.SMSSettings;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.sms.DSISMSListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.sms.SMDataImpl;
import com.harmanbecker.dsi.sms.SMListEntryImpl;
import com.harmanbecker.dsi.sms.SMSSettingsImpl;
import com.harmanbecker.dsi.sms.SMStatusReportDataImpl;
import com.harmanbecker.dsi.sms.SMStorageImpl;

public class DSISMSListenerImpl extends DSIListenerImpl
{
    public DSISMSListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)25, 0);
    }
    
    public DSISMSListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)25, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateSMIndication(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSMIndication(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsismsListener = (DSISMSListener)iterator.next();
            try {
                if (null != dsismsListener && this.isSetNotification(dsismsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.updateSMIndication(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSMIndication' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSMIndication' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSMIndication' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSMIndication!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISMSListener dsismsListener2 = dsismsListener;
                if (null != dsismsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener2.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void updateSMSSettings(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSMSSettings(...)");
        }
        final SMSSettingsImpl smsSettingsImpl = new SMSSettingsImpl();
        smsSettingsImpl.decodePayload(dsiStream);
        final SMSSettingsImpl smsSettingsImpl2 = smsSettingsImpl;
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsismsListener = (DSISMSListener)iterator.next();
            try {
                if (null != dsismsListener && this.isSetNotification(dsismsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.updateSMSSettings(smsSettingsImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSMSSettings' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSMSSettings' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSMSSettings' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSMSSettings!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISMSListener dsismsListener2 = dsismsListener;
                if (null != dsismsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener2.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void updateSMStorages(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSMStorages(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final SMStorageImpl[] array = new SMStorageImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new SMStorageImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final SMStorageImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsismsListener = (DSISMSListener)iterator.next();
            try {
                if (null != dsismsListener && this.isSetNotification(dsismsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.updateSMStorages(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSMStorages' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSMStorages' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSMStorages' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSMStorages!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISMSListener dsismsListener2 = dsismsListener;
                if (null != dsismsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener2.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void updateSMList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSMList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final SMListEntryImpl[] array = new SMListEntryImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new SMListEntryImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final SMListEntryImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsismsListener = (DSISMSListener)iterator.next();
            try {
                if (null != dsismsListener && this.isSetNotification(dsismsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.updateSMList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSMList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSMList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSMList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSMList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISMSListener dsismsListener2 = dsismsListener;
                if (null != dsismsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener2.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void updateSMOverflowIndication(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSMOverflowIndication(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsismsListener = (DSISMSListener)iterator.next();
            try {
                if (null != dsismsListener && this.isSetNotification(dsismsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.updateSMOverflowIndication(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSMOverflowIndication' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSMOverflowIndication' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSMOverflowIndication' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSMOverflowIndication!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISMSListener dsismsListener2 = dsismsListener;
                if (null != dsismsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener2.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void updateSMSConnected(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSMSConnected(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsismsListener = (DSISMSListener)iterator.next();
            try {
                if (null != dsismsListener && this.isSetNotification(dsismsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.updateSMSConnected(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSMSConnected' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSMSConnected' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSMSConnected' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSMSConnected!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISMSListener dsismsListener2 = dsismsListener;
                if (null != dsismsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener2.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void updateSMCenterNumber(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSMCenterNumber(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsismsListener = (DSISMSListener)iterator.next();
            try {
                if (null != dsismsListener && this.isSetNotification(dsismsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.updateSMCenterNumber(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSMCenterNumber' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSMCenterNumber' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSMCenterNumber' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSMCenterNumber!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISMSListener dsismsListener2 = dsismsListener;
                if (null != dsismsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener2.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void readSMDetails(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling readSMDetails(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final SMDataImpl smDataImpl = new SMDataImpl();
        smDataImpl.decodePayload(dsiStream);
        DSISMSListener dsismsListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsismsListener = (DSISMSListener)super.listeners.get(i);
                if (null != dsismsListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.readSMDetails(elementInt, smDataImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'readSMDetails' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'readSMDetails' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'readSMDetails' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of readSMDetails!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void setSMStatusRead(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setSMStatusRead(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsismsListener = (DSISMSListener)super.listeners.get(i);
                if (null != dsismsListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.setSMStatusRead(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setSMStatusRead' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setSMStatusRead' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setSMStatusRead' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setSMStatusRead!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void sendTextSM(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling sendTextSM(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsismsListener = (DSISMSListener)super.listeners.get(i);
                if (null != dsismsListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.sendTextSM(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'sendTextSM' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'sendTextSM' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'sendTextSM' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of sendTextSM!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void storeTextSM(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling storeTextSM(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsismsListener = (DSISMSListener)super.listeners.get(i);
                if (null != dsismsListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.storeTextSM(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'storeTextSM' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'storeTextSM' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'storeTextSM' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of storeTextSM!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void deleteSM(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling deleteSM(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsismsListener = (DSISMSListener)super.listeners.get(i);
                if (null != dsismsListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.deleteSM(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'deleteSM' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'deleteSM' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'deleteSM' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of deleteSM!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void deleteAllSM(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling deleteAllSM(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsismsListener = (DSISMSListener)super.listeners.get(i);
                if (null != dsismsListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.deleteAllSM(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'deleteAllSM' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'deleteAllSM' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'deleteAllSM' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of deleteAllSM!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void setCenterNumber(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setCenterNumber(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsismsListener = (DSISMSListener)super.listeners.get(i);
                if (null != dsismsListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.setCenterNumber(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setCenterNumber' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setCenterNumber' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setCenterNumber' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setCenterNumber!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void setValidityPeriod(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setValidityPeriod(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsismsListener = (DSISMSListener)super.listeners.get(i);
                if (null != dsismsListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.setValidityPeriod(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setValidityPeriod' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setValidityPeriod' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setValidityPeriod' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setValidityPeriod!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void setDeliveryReport(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setDeliveryReport(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsismsListener = (DSISMSListener)super.listeners.get(i);
                if (null != dsismsListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.setDeliveryReport(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setDeliveryReport' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setDeliveryReport' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setDeliveryReport' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setDeliveryReport!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void setStoreSMOnSend(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setStoreSMOnSend(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSISMSListener dsismsListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsismsListener = (DSISMSListener)super.listeners.get(i);
                if (null != dsismsListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.setStoreSMOnSend(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setStoreSMOnSend' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setStoreSMOnSend' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setStoreSMOnSend' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setStoreSMOnSend!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
    
    public void readStatusReportDetails(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling readStatusReportDetails(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final SMStatusReportDataImpl smStatusReportDataImpl = new SMStatusReportDataImpl();
        smStatusReportDataImpl.decodePayload(dsiStream);
        DSISMSListener dsismsListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsismsListener = (DSISMSListener)super.listeners.get(i);
                if (null != dsismsListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsismsListener.readStatusReportDetails(elementInt, smStatusReportDataImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'readStatusReportDetails' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'readStatusReportDetails' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'readStatusReportDetails' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of readStatusReportDetails!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISMSListener!", 0);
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
                    this.updateSMIndication(dsiStream);
                    break;
                }
                case 2: {
                    this.updateSMSSettings(dsiStream);
                    break;
                }
                case 3: {
                    this.updateSMStorages(dsiStream);
                    break;
                }
                case 4: {
                    this.updateSMList(dsiStream);
                    break;
                }
                case 5: {
                    this.updateSMOverflowIndication(dsiStream);
                    break;
                }
                case 6: {
                    this.updateSMSConnected(dsiStream);
                    break;
                }
                case 7: {
                    this.updateSMCenterNumber(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSISMS listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
                    break;
                }
            }
        }
    }
    
    public void processResponse(final DSIStream storeSMOnSend) {
        if (null != storeSMOnSend) {
            try {
                switch (storeSMOnSend.getSubType()) {
                    case 2000: {
                        this.readSMDetails(storeSMOnSend);
                        break;
                    }
                    case 2001: {
                        this.setSMStatusRead(storeSMOnSend);
                        break;
                    }
                    case 2002: {
                        this.sendTextSM(storeSMOnSend);
                        break;
                    }
                    case 2003: {
                        this.storeTextSM(storeSMOnSend);
                        break;
                    }
                    case 2004: {
                        this.deleteSM(storeSMOnSend);
                        break;
                    }
                    case 2005: {
                        this.deleteAllSM(storeSMOnSend);
                        break;
                    }
                    case 2006: {
                        this.setCenterNumber(storeSMOnSend);
                        break;
                    }
                    case 2007: {
                        this.setValidityPeriod(storeSMOnSend);
                        break;
                    }
                    case 2008: {
                        this.setDeliveryReport(storeSMOnSend);
                        break;
                    }
                    case 2009: {
                        this.setStoreSMOnSend(storeSMOnSend);
                        break;
                    }
                    case 2010: {
                        this.readStatusReportDetails(storeSMOnSend);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSISMS listener error : unhandled response type " + String.valueOf(storeSMOnSend.getSubType()));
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
