// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.calllists;

import org.dsi.ifc.calllists.ListEntry;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.calllists.DSICallListsListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.calllists.ListEntryImpl;

public class DSICallListsListenerImpl extends DSIListenerImpl
{
    public DSICallListsListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)36, 0);
    }
    
    public DSICallListsListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)36, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateMEDataValidity(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMEDataValidity(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSICallListsListener dsiCallListsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiCallListsListener = (DSICallListsListener)iterator.next();
            try {
                if (null != dsiCallListsListener && this.isSetNotification(dsiCallListsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener.updateMEDataValidity(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMEDataValidity' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMEDataValidity' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMEDataValidity' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMEDataValidity!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSICallListsListener dsiCallListsListener2 = dsiCallListsListener;
                if (null != dsiCallListsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener2.asyncException(8101, "class cast exception in installed listeners of DSICallListsListener!", 0);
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
    
    public void updateLastDialedNumbersHU(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLastDialedNumbersHU(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ListEntryImpl[] array = new ListEntryImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ListEntryImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ListEntryImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSICallListsListener dsiCallListsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiCallListsListener = (DSICallListsListener)iterator.next();
            try {
                if (null != dsiCallListsListener && this.isSetNotification(dsiCallListsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener.updateLastDialedNumbersHU(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLastDialedNumbersHU' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLastDialedNumbersHU' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLastDialedNumbersHU' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLastDialedNumbersHU!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSICallListsListener dsiCallListsListener2 = dsiCallListsListener;
                if (null != dsiCallListsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener2.asyncException(8101, "class cast exception in installed listeners of DSICallListsListener!", 0);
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
    
    public void updateLastDialedNumbersME(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLastDialedNumbersME(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ListEntryImpl[] array = new ListEntryImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ListEntryImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ListEntryImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSICallListsListener dsiCallListsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiCallListsListener = (DSICallListsListener)iterator.next();
            try {
                if (null != dsiCallListsListener && this.isSetNotification(dsiCallListsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener.updateLastDialedNumbersME(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLastDialedNumbersME' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLastDialedNumbersME' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLastDialedNumbersME' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLastDialedNumbersME!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSICallListsListener dsiCallListsListener2 = dsiCallListsListener;
                if (null != dsiCallListsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener2.asyncException(8101, "class cast exception in installed listeners of DSICallListsListener!", 0);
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
    
    public void updateLastAnsweredNumbersHU(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLastAnsweredNumbersHU(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ListEntryImpl[] array = new ListEntryImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ListEntryImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ListEntryImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSICallListsListener dsiCallListsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiCallListsListener = (DSICallListsListener)iterator.next();
            try {
                if (null != dsiCallListsListener && this.isSetNotification(dsiCallListsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener.updateLastAnsweredNumbersHU(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLastAnsweredNumbersHU' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLastAnsweredNumbersHU' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLastAnsweredNumbersHU' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLastAnsweredNumbersHU!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSICallListsListener dsiCallListsListener2 = dsiCallListsListener;
                if (null != dsiCallListsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener2.asyncException(8101, "class cast exception in installed listeners of DSICallListsListener!", 0);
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
    
    public void updateLastAnsweredNumbersME(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLastAnsweredNumbersME(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ListEntryImpl[] array = new ListEntryImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ListEntryImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ListEntryImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSICallListsListener dsiCallListsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiCallListsListener = (DSICallListsListener)iterator.next();
            try {
                if (null != dsiCallListsListener && this.isSetNotification(dsiCallListsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener.updateLastAnsweredNumbersME(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLastAnsweredNumbersME' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLastAnsweredNumbersME' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLastAnsweredNumbersME' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLastAnsweredNumbersME!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSICallListsListener dsiCallListsListener2 = dsiCallListsListener;
                if (null != dsiCallListsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener2.asyncException(8101, "class cast exception in installed listeners of DSICallListsListener!", 0);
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
    
    public void updateMissedNumbersHU(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMissedNumbersHU(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ListEntryImpl[] array = new ListEntryImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ListEntryImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ListEntryImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSICallListsListener dsiCallListsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiCallListsListener = (DSICallListsListener)iterator.next();
            try {
                if (null != dsiCallListsListener && this.isSetNotification(dsiCallListsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener.updateMissedNumbersHU(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMissedNumbersHU' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMissedNumbersHU' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMissedNumbersHU' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMissedNumbersHU!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSICallListsListener dsiCallListsListener2 = dsiCallListsListener;
                if (null != dsiCallListsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener2.asyncException(8101, "class cast exception in installed listeners of DSICallListsListener!", 0);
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
    
    public void updateMissedNumbersME(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMissedNumbersME(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ListEntryImpl[] array = new ListEntryImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ListEntryImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ListEntryImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSICallListsListener dsiCallListsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiCallListsListener = (DSICallListsListener)iterator.next();
            try {
                if (null != dsiCallListsListener && this.isSetNotification(dsiCallListsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener.updateMissedNumbersME(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMissedNumbersME' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMissedNumbersME' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMissedNumbersME' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMissedNumbersME!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSICallListsListener dsiCallListsListener2 = dsiCallListsListener;
                if (null != dsiCallListsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener2.asyncException(8101, "class cast exception in installed listeners of DSICallListsListener!", 0);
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
    
    public void updateMissedCallIndicator(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMissedCallIndicator(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSICallListsListener dsiCallListsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiCallListsListener = (DSICallListsListener)iterator.next();
            try {
                if (null != dsiCallListsListener && this.isSetNotification(dsiCallListsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener.updateMissedCallIndicator(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMissedCallIndicator' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMissedCallIndicator' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMissedCallIndicator' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMissedCallIndicator!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSICallListsListener dsiCallListsListener2 = dsiCallListsListener;
                if (null != dsiCallListsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener2.asyncException(8101, "class cast exception in installed listeners of DSICallListsListener!", 0);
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
    
    public void updateIsReverted(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateIsReverted(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSICallListsListener dsiCallListsListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiCallListsListener = (DSICallListsListener)iterator.next();
            try {
                if (null != dsiCallListsListener && this.isSetNotification(dsiCallListsListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener.updateIsReverted(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateIsReverted' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateIsReverted' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateIsReverted' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateIsReverted!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSICallListsListener dsiCallListsListener2 = dsiCallListsListener;
                if (null != dsiCallListsListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiCallListsListener2.asyncException(8101, "class cast exception in installed listeners of DSICallListsListener!", 0);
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
    
    public void processNotification(final DSIStream dsiStream) throws IOException {
        if (null != dsiStream) {
            switch (dsiStream.getSubType()) {
                case 1: {
                    this.updateMEDataValidity(dsiStream);
                    break;
                }
                case 2: {
                    this.updateLastDialedNumbersHU(dsiStream);
                    break;
                }
                case 3: {
                    this.updateLastDialedNumbersME(dsiStream);
                    break;
                }
                case 4: {
                    this.updateLastAnsweredNumbersHU(dsiStream);
                    break;
                }
                case 5: {
                    this.updateLastAnsweredNumbersME(dsiStream);
                    break;
                }
                case 6: {
                    this.updateMissedNumbersHU(dsiStream);
                    break;
                }
                case 7: {
                    this.updateMissedNumbersME(dsiStream);
                    break;
                }
                case 8: {
                    this.updateMissedCallIndicator(dsiStream);
                    break;
                }
                case 9: {
                    this.updateIsReverted(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSICallLists listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
                    break;
                }
            }
        }
    }
    
    public void processResponse(final DSIStream dsiStream) {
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
