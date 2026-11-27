// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.vcardexchange;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.addressbook.ADBDataSet;
import com.harmanbecker.dsi.addressbook.ADBDataSetImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.vcardexchange.DSIVCardExchangeListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;

public class DSIVCardExchangeListenerImpl extends DSIListenerImpl
{
    public DSIVCardExchangeListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)54, 0);
    }
    
    public DSIVCardExchangeListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)54, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateSdCardLeftInserted(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSdCardLeftInserted(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsivCardExchangeListener = (DSIVCardExchangeListener)iterator.next();
            try {
                if (null != dsivCardExchangeListener && this.isSetNotification(dsivCardExchangeListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.updateSdCardLeftInserted(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSdCardLeftInserted' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSdCardLeftInserted' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSdCardLeftInserted' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSdCardLeftInserted!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIVCardExchangeListener dsivCardExchangeListener2 = dsivCardExchangeListener;
                if (null != dsivCardExchangeListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener2.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void updateSdCardRightInserted(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSdCardRightInserted(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsivCardExchangeListener = (DSIVCardExchangeListener)iterator.next();
            try {
                if (null != dsivCardExchangeListener && this.isSetNotification(dsivCardExchangeListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.updateSdCardRightInserted(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSdCardRightInserted' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSdCardRightInserted' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSdCardRightInserted' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSdCardRightInserted!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIVCardExchangeListener dsivCardExchangeListener2 = dsivCardExchangeListener;
                if (null != dsivCardExchangeListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener2.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void updateUsbStickInserted(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateUsbStickInserted(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsivCardExchangeListener = (DSIVCardExchangeListener)iterator.next();
            try {
                if (null != dsivCardExchangeListener && this.isSetNotification(dsivCardExchangeListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.updateUsbStickInserted(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateUsbStickInserted' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateUsbStickInserted' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateUsbStickInserted' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateUsbStickInserted!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIVCardExchangeListener dsivCardExchangeListener2 = dsivCardExchangeListener;
                if (null != dsivCardExchangeListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener2.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void updateScanProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateScanProgress(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsivCardExchangeListener = (DSIVCardExchangeListener)iterator.next();
            try {
                if (null != dsivCardExchangeListener && this.isSetNotification(dsivCardExchangeListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.updateScanProgress(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateScanProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateScanProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateScanProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateScanProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIVCardExchangeListener dsivCardExchangeListener2 = dsivCardExchangeListener;
                if (null != dsivCardExchangeListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener2.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void updateImportProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateImportProgress(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsivCardExchangeListener = (DSIVCardExchangeListener)iterator.next();
            try {
                if (null != dsivCardExchangeListener && this.isSetNotification(dsivCardExchangeListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.updateImportProgress(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateImportProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateImportProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateImportProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateImportProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIVCardExchangeListener dsivCardExchangeListener2 = dsivCardExchangeListener;
                if (null != dsivCardExchangeListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener2.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void updateObjectPushInProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateObjectPushInProgress(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsivCardExchangeListener = (DSIVCardExchangeListener)iterator.next();
            try {
                if (null != dsivCardExchangeListener && this.isSetNotification(dsivCardExchangeListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.updateObjectPushInProgress(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateObjectPushInProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateObjectPushInProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateObjectPushInProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateObjectPushInProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIVCardExchangeListener dsivCardExchangeListener2 = dsivCardExchangeListener;
                if (null != dsivCardExchangeListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener2.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void updateExportProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateExportProgress(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsivCardExchangeListener = (DSIVCardExchangeListener)iterator.next();
            try {
                if (null != dsivCardExchangeListener && this.isSetNotification(dsivCardExchangeListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.updateExportProgress(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateExportProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateExportProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateExportProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateExportProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIVCardExchangeListener dsivCardExchangeListener2 = dsivCardExchangeListener;
                if (null != dsivCardExchangeListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener2.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void updateViewSize(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateViewSize(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsivCardExchangeListener = (DSIVCardExchangeListener)iterator.next();
            try {
                if (null != dsivCardExchangeListener && this.isSetNotification(dsivCardExchangeListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.updateViewSize(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateViewSize' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateViewSize' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateViewSize' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateViewSize!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIVCardExchangeListener dsivCardExchangeListener2 = dsivCardExchangeListener;
                if (null != dsivCardExchangeListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener2.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void viewResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling viewResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final ADBDataSetImpl[] array = new ADBDataSetImpl[elementInt2];
        if (null != array) {
            for (int i = 0; i < elementInt2; ++i) {
                array[i] = new ADBDataSetImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsivCardExchangeListener = (DSIVCardExchangeListener)super.listeners.get(j);
                if (null != dsivCardExchangeListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.viewResult(elementInt, array);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'viewResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'viewResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'viewResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of viewResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void invalidData(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling invalidData(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsivCardExchangeListener = (DSIVCardExchangeListener)super.listeners.get(i);
                if (null != dsivCardExchangeListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.invalidData(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'invalidData' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'invalidData' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'invalidData' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of invalidData!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void spellerResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling spellerResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final ADBDataSetImpl[] array = new ADBDataSetImpl[elementInt2];
        if (null != array) {
            for (int i = 0; i < elementInt2; ++i) {
                array[i] = new ADBDataSetImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final long elementLong = dsiStream.getElementLong();
        final String elementString = dsiStream.getElementString();
        final String elementString2 = dsiStream.getElementString();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsivCardExchangeListener = (DSIVCardExchangeListener)super.listeners.get(j);
                if (null != dsivCardExchangeListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.spellerResult(elementInt, array, elementLong, elementString, elementString2, elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'spellerResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'spellerResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'spellerResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of spellerResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void importVCardResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling importVCardResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final long elementLong = dsiStream.getElementLong();
        final long elementLong2 = dsiStream.getElementLong();
        final int elementInt2 = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsivCardExchangeListener = (DSIVCardExchangeListener)super.listeners.get(i);
                if (null != dsivCardExchangeListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.importVCardResult(elementInt, elementLong, elementLong2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'importVCardResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'importVCardResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'importVCardResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of importVCardResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void exportVCardResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling exportVCardResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final long elementLong = dsiStream.getElementLong();
        final long elementLong2 = dsiStream.getElementLong();
        final int elementInt2 = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsivCardExchangeListener = (DSIVCardExchangeListener)super.listeners.get(i);
                if (null != dsivCardExchangeListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.exportVCardResult(elementInt, elementLong, elementLong2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'exportVCardResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'exportVCardResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'exportVCardResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of exportVCardResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
    
    public void setSortOrderResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setSortOrderResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIVCardExchangeListener dsivCardExchangeListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsivCardExchangeListener = (DSIVCardExchangeListener)super.listeners.get(i);
                if (null != dsivCardExchangeListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsivCardExchangeListener.setSortOrderResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'setSortOrderResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'setSortOrderResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'setSortOrderResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of setSortOrderResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIVCardExchangeListener!", 0);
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
                    this.updateSdCardLeftInserted(dsiStream);
                    break;
                }
                case 2: {
                    this.updateSdCardRightInserted(dsiStream);
                    break;
                }
                case 3: {
                    this.updateUsbStickInserted(dsiStream);
                    break;
                }
                case 4: {
                    this.updateScanProgress(dsiStream);
                    break;
                }
                case 5: {
                    this.updateImportProgress(dsiStream);
                    break;
                }
                case 6: {
                    this.updateObjectPushInProgress(dsiStream);
                    break;
                }
                case 7: {
                    this.updateExportProgress(dsiStream);
                    break;
                }
                case 8: {
                    this.updateViewSize(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIVCardExchange listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
                    break;
                }
            }
        }
    }
    
    public void processResponse(final DSIStream sortOrderResult) {
        if (null != sortOrderResult) {
            try {
                switch (sortOrderResult.getSubType()) {
                    case 2000: {
                        this.viewResult(sortOrderResult);
                        break;
                    }
                    case 2001: {
                        this.invalidData(sortOrderResult);
                        break;
                    }
                    case 2002: {
                        this.spellerResult(sortOrderResult);
                        break;
                    }
                    case 2003: {
                        this.importVCardResult(sortOrderResult);
                        break;
                    }
                    case 2004: {
                        this.exportVCardResult(sortOrderResult);
                        break;
                    }
                    case 2005: {
                        this.setSortOrderResult(sortOrderResult);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIVCardExchange listener error : unhandled response type " + String.valueOf(sortOrderResult.getSubType()));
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
