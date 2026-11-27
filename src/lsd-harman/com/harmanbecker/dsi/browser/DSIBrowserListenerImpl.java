// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.browser;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.browser.Medium;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.browser.DSIBrowserListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.browser.MediumImpl;

public class DSIBrowserListenerImpl extends DSIListenerImpl
{
    public DSIBrowserListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)13, 0);
    }
    
    public DSIBrowserListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)13, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateBrowserState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBrowserState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIBrowserListener dsiBrowserListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBrowserListener = (DSIBrowserListener)iterator.next();
            try {
                if (null != dsiBrowserListener && this.isSetNotification(dsiBrowserListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener.updateBrowserState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateBrowserState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateBrowserState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBrowserState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateBrowserState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBrowserListener dsiBrowserListener2 = dsiBrowserListener;
                if (null != dsiBrowserListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener2.asyncException(8101, "class cast exception in installed listeners of DSIBrowserListener!", 0);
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
    
    public void updatePageTitle(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePageTitle(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSIBrowserListener dsiBrowserListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBrowserListener = (DSIBrowserListener)iterator.next();
            try {
                if (null != dsiBrowserListener && this.isSetNotification(dsiBrowserListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener.updatePageTitle(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePageTitle' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePageTitle' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePageTitle' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePageTitle!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBrowserListener dsiBrowserListener2 = dsiBrowserListener;
                if (null != dsiBrowserListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener2.asyncException(8101, "class cast exception in installed listeners of DSIBrowserListener!", 0);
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
    
    public void updateActiveUrl(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateActiveUrl(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSIBrowserListener dsiBrowserListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBrowserListener = (DSIBrowserListener)iterator.next();
            try {
                if (null != dsiBrowserListener && this.isSetNotification(dsiBrowserListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener.updateActiveUrl(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateActiveUrl' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateActiveUrl' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActiveUrl' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateActiveUrl!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBrowserListener dsiBrowserListener2 = dsiBrowserListener;
                if (null != dsiBrowserListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener2.asyncException(8101, "class cast exception in installed listeners of DSIBrowserListener!", 0);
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
    
    public void updateZoomFactor(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateZoomFactor(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIBrowserListener dsiBrowserListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBrowserListener = (DSIBrowserListener)iterator.next();
            try {
                if (null != dsiBrowserListener && this.isSetNotification(dsiBrowserListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener.updateZoomFactor(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateZoomFactor' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateZoomFactor' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateZoomFactor' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateZoomFactor!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBrowserListener dsiBrowserListener2 = dsiBrowserListener;
                if (null != dsiBrowserListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener2.asyncException(8101, "class cast exception in installed listeners of DSIBrowserListener!", 0);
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
    
    public void updateAvailableMediaList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAvailableMediaList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final MediumImpl[] array = new MediumImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new MediumImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final MediumImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIBrowserListener dsiBrowserListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBrowserListener = (DSIBrowserListener)iterator.next();
            try {
                if (null != dsiBrowserListener && this.isSetNotification(dsiBrowserListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener.updateAvailableMediaList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAvailableMediaList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAvailableMediaList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAvailableMediaList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAvailableMediaList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBrowserListener dsiBrowserListener2 = dsiBrowserListener;
                if (null != dsiBrowserListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener2.asyncException(8101, "class cast exception in installed listeners of DSIBrowserListener!", 0);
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
    
    public void updateCurrMedium(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCurrMedium(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIBrowserListener dsiBrowserListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBrowserListener = (DSIBrowserListener)iterator.next();
            try {
                if (null != dsiBrowserListener && this.isSetNotification(dsiBrowserListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener.updateCurrMedium(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCurrMedium' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCurrMedium' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCurrMedium' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCurrMedium!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBrowserListener dsiBrowserListener2 = dsiBrowserListener;
                if (null != dsiBrowserListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener2.asyncException(8101, "class cast exception in installed listeners of DSIBrowserListener!", 0);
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
    
    public void updatePreference(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePreference(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final String elementString = dsiStream.getElementString();
        DSIBrowserListener dsiBrowserListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBrowserListener = (DSIBrowserListener)super.listeners.get(i);
                if (null != dsiBrowserListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener.updatePreference(elementInt, elementInt2, elementString);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePreference' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePreference' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePreference' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePreference!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBrowserListener!", 0);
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
    
    public void startBrowser(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling startBrowser(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIBrowserListener dsiBrowserListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBrowserListener = (DSIBrowserListener)super.listeners.get(i);
                if (null != dsiBrowserListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener.startBrowser(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'startBrowser' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'startBrowser' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'startBrowser' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of startBrowser!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBrowserListener!", 0);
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
    
    public void updateButtonState(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateButtonState(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIBrowserListener dsiBrowserListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBrowserListener = (DSIBrowserListener)super.listeners.get(i);
                if (null != dsiBrowserListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener.updateButtonState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateButtonState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateButtonState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateButtonState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of updateButtonState!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBrowserListener!", 0);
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
    
    public void updateError(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateError(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIBrowserListener dsiBrowserListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBrowserListener = (DSIBrowserListener)super.listeners.get(i);
                if (null != dsiBrowserListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBrowserListener.updateError(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateError' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateError' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateError' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of updateError!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBrowserListener!", 0);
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
                    this.updateBrowserState(dsiStream);
                    break;
                }
                case 2: {
                    this.updatePageTitle(dsiStream);
                    break;
                }
                case 3: {
                    this.updateActiveUrl(dsiStream);
                    break;
                }
                case 4: {
                    this.updateZoomFactor(dsiStream);
                    break;
                }
                case 5: {
                    this.updateAvailableMediaList(dsiStream);
                    break;
                }
                case 6: {
                    this.updateCurrMedium(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIBrowser listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.updatePreference(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.startBrowser(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.updateButtonState(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.updateError(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIBrowser listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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
