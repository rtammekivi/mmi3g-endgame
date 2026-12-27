// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.settings.app;

import org.dsi.ifc.carkombi.SBCMenueDisplayCapabilities;
import org.dsi.ifc.carkombi.SSIACapabilities;
import org.dsi.ifc.carkombi.SBCCapabilities;
import de.audi.atip.hmi.model.MetricsModel;
import de.audi.atip.metrics.Consumption;
import de.audi.atip.metrics.Volume;
import de.audi.atip.metrics.Pressure;
import de.audi.atip.metrics.Speed;
import de.audi.atip.metrics.Distance;
import de.audi.atip.metrics.Temperature;
import org.dsi.ifc.carkombi.SBCWarningSpeed;
import org.dsi.ifc.carkombi.SBordComputerDisplayData;
import org.dsi.ifc.carkombi.SClockModus;
import de.audi.atip.metrics.Metrics;
import org.dsi.ifc.carkombi.SOilInspectionService;
import org.dsi.ifc.carkombi.SServiceInformation;
import org.dsi.ifc.base.DSIListener;
import de.audi.atip.i18n.I18NTarget;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIFatalException;
import java.util.Date;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.base.Framework;
import org.dsi.ifc.carkombi.SClockTime;
import org.dsi.ifc.carkombi.SClockDate;
import org.dsi.ifc.carkombi.SSettingsCapabilities;
import java.util.Calendar;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.sysapp.ClampStateListener;
import de.audi.atip.sysapp.SpeedThresholdListener;
import org.dsi.ifc.carkombi.DSICarKombiListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.tghu.settings.app.AppSettings;

public class CombiProcessor implements ChoiceListener, RangeListener, DSICarKombiListener, SpeedThresholdListener, ClampStateListener
{
    static boolean DEBUG;
    private static final int CLOCKSOURCE_DCF77 = 0;
    private static final int CLOCKSOURCE_QUARZ = 1;
    private static final int CLOCKSOURCE_GPS = 2;
    AppSettings appSettings;
    short[] attributes;
    private int carViewOptionClock;
    private ChoiceModelApp timeSoftkeyAvailableChoice;
    private int carViewOptionCentralUnitMaster;
    int clockSourceIndex;
    private SysApp sysApp;
    private boolean clamp15On;
    private static boolean speedBelowThreshold;
    private Calendar calendar;
    private Calendar dateCalendar;
    private Calendar timeCalendar;
    private static final int IGN_BIT = 1;
    private static final int SPEED_BIT = 2;
    private static final int IGN_MASK = 2;
    private static final int SPEED_MASK = 4;
    private static final int VISIBILITY_MASK = 1;
    private static int[] availableConstants;
    private SSettingsCapabilities lastSSettingsCapabilities;
    
    public void setDSIValue(int n) {
        System.out.println((String)"#####  CombiProcessor.setDSIValue");
        SClockTime sClockTime;
        switch (n) {
            case 0: {
                SClockDate sClockDate = new SClockDate((short)7, (short)8, (short)9);
                this.updateClockDate((SClockDate)sClockDate, (int)1);
                break;
            }
            case 1: {
                sClockTime = new SClockTime((short)9, (short)10, (short)11, (short)0, (boolean)false);
                this.updateClockTime((SClockTime)sClockTime, (int)1);
                break;
            }
            default:
        }
    }
    
    public CombiProcessor(final AppSettings appSettings) {
        this.attributes = new short[] { 3, 4, 16, 5, 17, 15, 12, 11, 9, 13, 20, 10, 14 };
        this.clockSourceIndex = -1;
        this.calendar = Calendar.getInstance();
        this.dateCalendar = Calendar.getInstance();
        this.timeCalendar = Calendar.getInstance();
        this.lastSSettingsCapabilities = new SSettingsCapabilities(1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1);
        this.sysApp = Framework.getSysApp();
        this.appSettings = appSettings;
        ((DateMetric)appSettings.modelPool.settingsDateMetrics.getMetric()).setDate(((DateMetric)this.sysApp.getClock().getMetric()).getDate());
        ((DateMetric)appSettings.modelPool.settingsTimeMetrics.getMetric()).setDate(((DateMetric)this.sysApp.getClock().getMetric()).getDate());
        final int[] clockKey = { 3, 0, 0, 0, 0, 0, 20, 20 };
        this.carViewOptionClock = Framework.getStorageManager().getInt(clockKey, 0);
        final int[] masterKey = { 3, 0, 0, 0, 0, 0, 20, 23 };
        this.carViewOptionCentralUnitMaster = Framework.getStorageManager().getInt(masterKey, 0);
        this.timeSoftkeyAvailableChoice = (ChoiceModelApp)this.sysApp.getModel(79);
        this.timeSoftkeyAvailableChoice.setStatus(0);
        this.timeSoftkeyAvailableChoice.setValue(((this.carViewOptionClock & 0x1) == 0x0) ? 0 : 1);
        this.setCapabilityState(appSettings.modelPool.settingsTimeTimeAvailableChoice, 1);
        this.setCapabilityState(appSettings.modelPool.settingsTimeDateAvailableChoice, 1);
        this.setCapabilityState(appSettings.modelPool.timeSourceAvailabelChoice, 1);
        this.setCapabilityState(appSettings.modelPool.settingsTimeTimeFormatAvailableChoice, 1);
        this.setCapabilityState(appSettings.modelPool.settingsTimeDateFormatAvailableChoice, 1);
        appSettings.modelPool.settingsTimeTimeSourceChoice.setValue(CombiProcessor.sourceItem(appSettings.gpsClock.isEnabled() ? CLOCKSOURCE_GPS : CLOCKSOURCE_QUARZ));
        if ((this.carViewOptionCentralUnitMaster & 0x1) == 0x1) {
            appSettings.modelPool.settingsUnitsAvailableChoice.setValue(1);
            appSettings.modelPool.settingsUnitsAvailableChoice.setStatus(0);
        }
        else {
            appSettings.modelPool.settingsUnitsAvailableChoice.setValue(0);
            appSettings.modelPool.settingsUnitsAvailableChoice.setStatus(0);
        }
        this.createCombiListener();
        this.sysApp = Framework.getSysApp();
        this.sysApp.registerCallback(this, 1);
        this.sysApp.registerClampStateListener(this);
    }
    
    public void updateClampSState(final boolean b) {
    }
    
    public void updateClamp15State(final boolean clamp15On) {
        this.clamp15On = clamp15On;
        this.updateMenuEntryStates();
    }
    
    public void updateClampXState(final boolean b) {
    }
    
    private void updateMenuEntryStates() {
        this.updateClockMenuEntryStates();
    }
    
    public void exceedsUpperThreshold() {
        CombiProcessor.speedBelowThreshold = false;
        this.updateMenuEntryStates();
    }
    
    public void belowLowerThreshold() {
        CombiProcessor.speedBelowThreshold = true;
        this.updateMenuEntryStates();
    }
    
    public void itemSelected(final int n, final int n2, final int n3) {
        this.appSettings.logSettingsMain.log(10000000, 721044, n, n2);
    }
    
    public void keyTyped(final int n) {
    }
    
    public void keyPressed(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.keyPressed: id = " + n);
        }
    }
    
    public void keyReleased(final int n) {
    }
    
    public void decrement(final int n, final int n2) {
        this.appSettings.logSettingsMain.log(10000000, 721045, n, n2);
    }
    
    public void increment(final int n, final int n2) {
        this.appSettings.logSettingsMain.log(10000000, 721046, n, n2);
    }
    
    public void setTime(final Date time) {
        this.calendar.setTime(time);
        final SClockTime clockTime = new SClockTime((short)this.calendar.get(11), (short)this.calendar.get(12), (short)this.calendar.get(13), (short)0, false);
        try {
            this.appSettings.logSettingsDSICombi.log(1000000, 721047, clockTime);
            this.appSettings.dsiCarKombi.setClockTime(clockTime);
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721048, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721048, ex2);
        }
    }
    
    public void setDate(final Date time) {
        this.calendar.setTime(time);
        final SClockDate clockDate = new SClockDate((short)((this.calendar.get(1) - 2000 < 0) ? 0 : (this.calendar.get(1) - 2000)), (short)(this.calendar.get(2) + 1), (short)this.calendar.get(5));
        try {
            this.appSettings.logSettingsDSICombi.log(1000000, 721049, clockDate);
            this.appSettings.dsiCarKombi.setClockDate(clockDate);
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721050, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721050, ex2);
        }
    }
    
    public void setDateFormat(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.setDateFormat: dateFormat = " + n);
        }
        try {
            switch (n) {
                case 0: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721051);
                    this.appSettings.dsiCarKombi.setDateFormat(0);
                    break;
                }
                case 1: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721052);
                    this.appSettings.dsiCarKombi.setDateFormat(1);
                    break;
                }
                case 2: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721053);
                    this.appSettings.dsiCarKombi.setDateFormat(2);
                    break;
                }
                default:
            }
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721054, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721054, ex2);
        }
    }
    
    public void setClockFormat(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.setClockFormat: clockFormat = " + n);
        }
        try {
            switch (n) {
                case 0: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721055);
                    this.appSettings.dsiCarKombi.setClockFormat(0);
                    break;
                }
                case 1: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721056);
                    this.appSettings.dsiCarKombi.setClockFormat(1);
                    break;
                }
                default:
            }
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721057, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721057, ex2);
        }
    }
    
    public void setPressureUnit(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.setPressureUnit: pressureUnit = " + n);
        }
        try {
            switch (n) {
                case 0: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721058);
                    this.appSettings.dsiCarKombi.setPressureUnit(0);
                    break;
                }
                case 1: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721059);
                    this.appSettings.dsiCarKombi.setPressureUnit(1);
                    break;
                }
                case 2: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721060);
                    this.appSettings.dsiCarKombi.setPressureUnit(2);
                    break;
                }
                default:
            }
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721061, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721061, ex2);
        }
    }
    
    public void setDistanceSpeedUnit(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.setDistanceSpeedUnit: distanceSpeedUnit = " + n);
        }
        try {
            switch (n) {
                case 0: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721062);
                    this.appSettings.dsiCarKombi.setDistanceSpeedUnit(0);
                    break;
                }
                case 1: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721063);
                    this.appSettings.dsiCarKombi.setDistanceSpeedUnit(1);
                    break;
                }
                default:
            }
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721064, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721064, ex2);
        }
    }
    
    public void setDistanceUnit(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.setDistanceUnit.setDistanceUnit = " + n);
        }
        try {
            switch (n) {
                case 0: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721065);
                    this.appSettings.dsiCarKombi.setDistanceUnit(0);
                    break;
                }
                case 1: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721066);
                    this.appSettings.dsiCarKombi.setDistanceUnit(1);
                    break;
                }
                default:
            }
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721067, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721067, ex2);
        }
    }
    
    public void setTemperatureUnit(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.setDistanceUnit.setTemperatureUnit = " + n);
        }
        try {
            switch (n) {
                case 0: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721068);
                    this.appSettings.dsiCarKombi.setTemperatureUnit(0);
                    break;
                }
                case 1: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721069);
                    this.appSettings.dsiCarKombi.setTemperatureUnit(1);
                    break;
                }
                default:
            }
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721070, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721070, ex2);
        }
    }
    
    public void setConsumptionUnit(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.setDistanceUnit.setConsumptionUnit = " + n);
        }
        try {
            switch (n) {
                case 0: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721071);
                    this.appSettings.dsiCarKombi.setConsumptionUnit(1);
                    break;
                }
                case 1: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721072);
                    this.appSettings.dsiCarKombi.setConsumptionUnit(0);
                    break;
                }
                case 2: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721073);
                    this.appSettings.dsiCarKombi.setConsumptionUnit(2);
                    break;
                }
                case 3: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721074);
                    this.appSettings.dsiCarKombi.setConsumptionUnit(3);
                    break;
                }
                default:
            }
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721075, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721075, ex2);
        }
    }
    
    public void setVolumeUnit(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.setDistanceUnit.setVolumeUnit = " + n);
        }
        try {
            switch (n) {
                case 0: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721076);
                    this.appSettings.dsiCarKombi.setVolumeUnit(0);
                    break;
                }
                case 1: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721077);
                    this.appSettings.dsiCarKombi.setVolumeUnit(2);
                    break;
                }
                case 2: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721078);
                    this.appSettings.dsiCarKombi.setVolumeUnit(1);
                    break;
                }
                default:
            }
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721079, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721079, ex2);
        }
    }
    
    public void setLanguage(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.setLanguage: language = " + n);
        }
        try {
            if (this.appSettings.dsiCarKombi != null) {
                final String code = I18NTarget.LANGUAGES[n].getCode();
                this.appSettings.logSettingsDSICombi.log(1000000, 721080, code);
                int language = 1;
                if ("de_DE".equals(code)) {
                    language = 0;
                }
                else if ("en_GB".equals(code)) {
                    language = 1;
                }
                else if ("fr_FR".equals(code)) {
                    language = 3;
                }
                else if ("es_ES".equals(code)) {
                    language = 5;
                }
                else if ("it_IT".equals(code)) {
                    language = 4;
                }
                else if ("pt_PT".equals(code)) {
                    language = 6;
                }
                else if ("nl_NL".equals(code)) {
                    language = 14;
                }
                else if ("ru_RU".equals(code)) {
                    language = 8;
                }
                this.appSettings.logSettingsDSICombi.log(1000000, 721081, language);
                this.appSettings.dsiCarKombi.setLanguage(language);
                this.appSettings.dsiCarKombi.setBcLanguage(code);
            }
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721082, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721082, ex2);
        }
    }
    
    public void setLanguageOLD(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.setLanguage: language = " + n);
        }
        try {
            switch (n) {
                case 0: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721083);
                    this.appSettings.dsiCarKombi.setLanguage(0);
                    break;
                }
                case 1: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721084);
                    this.appSettings.dsiCarKombi.setLanguage(1);
                    break;
                }
                case 2: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721085);
                    this.appSettings.dsiCarKombi.setLanguage(2);
                    break;
                }
                case 3: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721086);
                    this.appSettings.dsiCarKombi.setLanguage(5);
                    break;
                }
                case 4: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721087);
                    this.appSettings.dsiCarKombi.setLanguage(3);
                    break;
                }
                case 5: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721088);
                    this.appSettings.dsiCarKombi.setLanguage(4);
                    break;
                }
                case 6: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721089);
                    this.appSettings.dsiCarKombi.setLanguage(14);
                    break;
                }
                case 7: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721090);
                    this.appSettings.dsiCarKombi.setLanguage(6);
                    break;
                }
                case 8: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721091);
                    this.appSettings.dsiCarKombi.setLanguage(8);
                    break;
                }
                default:
            }
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721082, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721082, ex2);
        }
    }
    
    static boolean isSpeedBelowThreshold() {
        return CombiProcessor.speedBelowThreshold;
    }
    
    private static int sourceItem(final int n) {
        return (n + 1) % 3;
    }
    
    void selectClockSource(final int item) {
        final int n = (item + 2) % 3;
        final boolean sourceAvailable = this.lastSSettingsCapabilities.getClockSource() == 2;
        if (n == CLOCKSOURCE_DCF77 && !sourceAvailable) {
            return;
        }
        this.appSettings.gpsClock.setEnabled(n == CLOCKSOURCE_GPS);
        if (sourceAvailable) {
            this.setClockSource(n == CLOCKSOURCE_GPS ? CLOCKSOURCE_QUARZ : n);
        }
        this.showClockSource(n == CLOCKSOURCE_GPS ? CLOCKSOURCE_QUARZ : this.clockSourceIndex);
    }
    
    private void showClockSource(final int n) {
        final int shown = (n == -1) ? CLOCKSOURCE_QUARZ : n;
        this.appSettings.modelPool.settingsTimeTimeSourceChoice.setValue(sourceItem((shown == CLOCKSOURCE_QUARZ && this.appSettings.gpsClock.isEnabled()) ? CLOCKSOURCE_GPS : shown));
    }
    
    public void setClockSource(final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("###  CombiProcessor.setClockSource: source = " + n);
        }
        try {
            switch (n) {
                case 0: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721092);
                    this.appSettings.dsiCarKombi.setClockSource(2);
                    break;
                }
                case 1: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721093);
                    this.appSettings.dsiCarKombi.setClockSource(1);
                    break;
                }
                case 2: {
                    this.appSettings.logSettingsDSICombi.log(1000000, 721094);
                    this.appSettings.dsiCarKombi.setClockSource(3);
                    break;
                }
                default:
            }
        }
        catch (final DSIFatalException ex) {
            this.appSettings.logSettingsMain.log(10000, 721095, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.appSettings.logSettingsMain.log(10000, 721095, ex2);
        }
    }
    
    public void asyncException(final int n, final String s, final int n2) {
    }
    
    void createCombiListener() {
        if (this.appSettings.dsiCarKombi != null) {
            try {
                this.appSettings.dsiCarKombi.setNotification(this.attributes, this);
            }
            catch (final DSINonFatalException ex) {
                this.appSettings.logSettingsMain.log(10000000, 721006);
                ex.printStackTrace();
            }
            catch (final DSIFatalException ex2) {
                this.appSettings.logSettingsMain.log(10000000, 721007);
                ex2.printStackTrace();
            }
        }
    }
    
    public void updateSIAServiceData(final SServiceInformation sServiceInformation, final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateSIAServiceData");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721096, sServiceInformation);
    }
    
    public void updateSIAOilInspection(final SOilInspectionService sOilInspectionService, final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateSIAOilInspection");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721097, sOilInspectionService);
    }
    
    public void updateClockDate(final SClockDate sClockDate, final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateClockDate");
        }
        this.appSettings.logSettingsDSITime.log(1000000, 721098, sClockDate, n);
        if (n != 1) {
            this.appSettings.logSettingsDSITime.log(1000000, 721011);
            return;
        }
        this.dateCalendar.setTime(((DateMetric)this.sysApp.getClock().getMetric()).getDate());
        this.dateCalendar.set(sClockDate.getYear() + 2000, (sClockDate.getMonath() == 0) ? 0 : (sClockDate.getMonath() - 1), sClockDate.getDay());
        final Date time = this.dateCalendar.getTime();
        this.appSettings.logSettingsDSITime.log(10000000, 721099, time);
        ((DateMetric)this.appSettings.modelPool.settingsDateMetrics.getMetric()).setDate(time);
        this.appSettings.modelPool.settingsDateMetrics.setMetric((DateMetric)this.appSettings.modelPool.settingsDateMetrics.getMetric());
    }
    
    public void updateClockTime(final SClockTime sClockTime, final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateClockTime");
        }
        this.appSettings.logSettingsDSITime.log(1000000, 721100, sClockTime, n);
        if (n != 1) {
            this.appSettings.logSettingsDSITime.log(1000000, 721011);
            return;
        }
        this.appSettings.gpsClock.reported(sClockTime);
        this.timeCalendar.setTime(((DateMetric)this.sysApp.getClock().getMetric()).getDate());
        this.timeCalendar.set(this.timeCalendar.get(1), this.timeCalendar.get(2), this.timeCalendar.get(5), sClockTime.getHours(), sClockTime.getMinutes(), sClockTime.getSecunds());
        final Date time = this.timeCalendar.getTime();
        this.appSettings.logSettingsDSITime.log(10000000, 721101, time);
        ((DateMetric)this.appSettings.modelPool.settingsTimeMetrics.getMetric()).setDate(time);
        this.appSettings.modelPool.settingsTimeMetrics.setMetric((DateMetric)this.appSettings.modelPool.settingsTimeMetrics.getMetric());
    }
    
    public void updateClockSource(final SClockModus sClockModus, final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateClockSource");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721102, sClockModus, n);
        if (n != 1) {
            this.appSettings.logSettingsDSICombi.log(1000000, 721011);
            return;
        }
        this.clockSourceIndex = -1;
        switch (sClockModus.getClockSource()) {
            case 2: {
                this.clockSourceIndex = 0;
                if (this.lastSSettingsCapabilities.getClock() != 0 || this.lastSSettingsCapabilities.getDate() != 0) {
                    this.appSettings.modelPool.settingsTimeMetrics.setStatus(0);
                    this.appSettings.modelPool.settingsDateMetrics.setStatus(0);
                    break;
                }
                break;
            }
            case 3: {
                this.clockSourceIndex = 2;
                break;
            }
            case 1: {
                this.clockSourceIndex = 1;
                if (this.lastSSettingsCapabilities.getClock() == 2 && this.lastSSettingsCapabilities.getDate() == 2) {
                    this.appSettings.modelPool.settingsTimeMetrics.setStatus(1);
                    this.appSettings.modelPool.settingsDateMetrics.setStatus(1);
                    break;
                }
                break;
            }
            default:
        }
        if (this.clockSourceIndex != -1) {
            this.showClockSource(this.clockSourceIndex);
        }
    }
    
    public void updateBCDisplay(final SBordComputerDisplayData sBordComputerDisplayData, final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateBCDisplay");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721103, sBordComputerDisplayData);
    }
    
    public void updateBCWarningVelocity(final SBCWarningSpeed sbcWarningSpeed, final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateBCWarningVelocity");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721104, sbcWarningSpeed);
    }
    
    public void updateShiftUpIndicationStatus(final boolean b, final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateShiftUpIndicationStatus");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721105, b);
    }
    
    public void updateLanguage(final int n, final int n2) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateLanguage");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721106, n);
        if (n2 != 1) {
            this.appSettings.logSettingsDSICombi.log(1000000, 721011);
            return;
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721107);
    }
    
    public void updateTemperatureUnit(final int n, final int n2) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateTemperatureUnit");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721108, n);
        if (n2 != 1) {
            this.appSettings.logSettingsDSICombi.log(1000000, 721011);
            return;
        }
        int value = -1;
        switch (n) {
            case 0: {
                value = 0;
                Temperature.setSystemUnit(1);
                Framework.getStartupManager().setLastmodeTemperature(1, true);
                break;
            }
            case 1: {
                value = 1;
                Temperature.setSystemUnit(2);
                Framework.getStartupManager().setLastmodeTemperature(2, true);
                break;
            }
            default:
        }
        if (value != -1) {
            Framework.getMessageDistributor().sendMessage(34);
            this.appSettings.modelPool.settingsUnitsTemperatureChoice.setValue(value);
        }
    }
    
    public void updateDistanceUnit(final int n, final int n2) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateDistanceUnit");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721109, n);
        if (n2 != 1) {
            this.appSettings.logSettingsDSICombi.log(1000000, 721011);
            return;
        }
        int value = -1;
        switch (n) {
            case 0: {
                value = 0;
                Distance.setSystemUnit(1);
                Framework.getStartupManager().setLastmodeDistance(1, true);
                break;
            }
            case 1: {
                value = 1;
                Distance.setSystemUnit(2);
                Framework.getStartupManager().setLastmodeDistance(2, true);
                break;
            }
            default:
        }
        if (value != -1) {
            Framework.getMessageDistributor().sendMessage(34);
            this.appSettings.modelPool.settingsUnitsDistanceChoice.setValue(value);
        }
    }
    
    public void updateDistanceSpeedUnit(final int n, final int n2) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateDistanceSpeedUnit");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721110, n);
        if (n2 != 1) {
            this.appSettings.logSettingsDSICombi.log(1000000, 721011);
            return;
        }
        int value = -1;
        switch (n) {
            case 0: {
                value = 0;
                Speed.setSystemUnit(1);
                Framework.getStartupManager().setLastmodeSpeed(1, true);
                break;
            }
            case 1: {
                value = 1;
                Speed.setSystemUnit(2);
                Framework.getStartupManager().setLastmodeSpeed(2, true);
                break;
            }
            default:
        }
        if (value != -1) {
            Framework.getMessageDistributor().sendMessage(34);
            this.appSettings.modelPool.settingsUnitsSpeedChoice.setValue(value);
        }
    }
    
    public void updatePressureUnit(final int n, final int n2) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updatePressureUnit");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721111, n);
        if (n2 != 1) {
            this.appSettings.logSettingsDSICombi.log(1000000, 721011);
            return;
        }
        int value = -1;
        switch (n) {
            case 0: {
                value = 0;
                Pressure.setSystemUnit(1);
                Framework.getStartupManager().setLastmodePressure(1, true);
                break;
            }
            case 2: {
                value = 2;
                break;
            }
            case 1: {
                value = 1;
                Pressure.setSystemUnit(2);
                Framework.getStartupManager().setLastmodePressure(2, true);
                break;
            }
            default:
        }
        if (value != -1) {
            Framework.getMessageDistributor().sendMessage(34);
            this.appSettings.modelPool.settingsUnitsPressureChoice.setValue(value);
        }
    }
    
    public void updateVolumeUnit(final int n, final int n2) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateVolumeUnit");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721112, n);
        if (n2 != 1) {
            this.appSettings.logSettingsDSICombi.log(1000000, 721011);
            return;
        }
        int value = -1;
        switch (n) {
            case 0: {
                value = 0;
                Volume.setSystemUnit(1);
                Framework.getStartupManager().setLastmodeVolume(1, true);
                break;
            }
            case 2: {
                value = 1;
                Volume.setSystemUnit(2);
                Framework.getStartupManager().setLastmodeVolume(2, true);
                break;
            }
            case 1: {
                value = 2;
                Volume.setSystemUnit(3);
                Framework.getStartupManager().setLastmodeVolume(3, true);
                break;
            }
            default:
        }
        if (value != -1) {
            Framework.getMessageDistributor().sendMessage(34);
            this.appSettings.modelPool.settingsUnitsVolumeChoice.setValue(value);
        }
    }
    
    public void updateConsumptionUnit(final int n, final int n2) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateConsumptionUnit");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721113, n);
        if (n2 != 1) {
            this.appSettings.logSettingsDSICombi.log(1000000, 721011);
            return;
        }
        int value = -1;
        switch (n) {
            case 1: {
                value = 0;
                Consumption.setSystemUnit(2);
                Framework.getStartupManager().setLastmodeConsumption(2, true);
                break;
            }
            case 0: {
                value = 1;
                Consumption.setSystemUnit(3);
                Framework.getStartupManager().setLastmodeConsumption(3, true);
                break;
            }
            case 2: {
                value = 2;
                Consumption.setSystemUnit(1);
                Framework.getStartupManager().setLastmodeConsumption(1, true);
                break;
            }
            case 3: {
                value = 3;
                Consumption.setSystemUnit(4);
                Framework.getStartupManager().setLastmodeConsumption(4, true);
                break;
            }
            default:
        }
        if (value != -1) {
            Framework.getMessageDistributor().sendMessage(34);
            this.appSettings.modelPool.settingsUnitsConsumptionChoice.setValue(value);
        }
    }
    
    public void updateClockFormat(final int n, final int n2) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateClockFormat");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721114, n, n2);
        if (n2 != 1) {
            this.appSettings.logSettingsDSICombi.log(1000000, 721011);
            return;
        }
        int value = -1;
        switch (n) {
            case 0: {
                value = 0;
                DateMetric.timeFormat = 10;
                ((MetricsModel)this.appSettings.modelPool.settingsTimeMetrics).formatChanged();
                ((MetricsModel)this.sysApp.getClock()).formatChanged();
                ((MetricsModel)this.appSettings.modelPool.settingsDateMetrics).formatChanged();
                break;
            }
            case 1: {
                value = 1;
                DateMetric.timeFormat = 11;
                ((MetricsModel)this.appSettings.modelPool.settingsTimeMetrics).formatChanged();
                ((MetricsModel)this.sysApp.getClock()).formatChanged();
                ((MetricsModel)this.appSettings.modelPool.settingsDateMetrics).formatChanged();
                break;
            }
            default:
        }
        if (value != -1) {
            Framework.getMessageDistributor().sendMessage(34);
            this.appSettings.modelPool.settingsTimeTimeFormatChoice.setValue(value);
        }
    }
    
    public void updateDateFormat(final int n, final int n2) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateDateFormat");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721115, n, n2);
        if (n2 != 1) {
            this.appSettings.logSettingsDSICombi.log(1000000, 721011);
            return;
        }
        int value = -1;
        switch (n) {
            case 0: {
                value = 0;
                DateMetric.dateFormat = 20;
                ((MetricsModel)this.appSettings.modelPool.settingsDateMetrics).formatChanged();
                ((MetricsModel)this.sysApp.getClock()).formatChanged();
                ((MetricsModel)this.appSettings.modelPool.settingsTimeMetrics).formatChanged();
                break;
            }
            case 1:
            case 2: {
                value = 1;
                DateMetric.dateFormat = 23;
                ((MetricsModel)this.appSettings.modelPool.settingsDateMetrics).formatChanged();
                ((MetricsModel)this.sysApp.getClock()).formatChanged();
                ((MetricsModel)this.appSettings.modelPool.settingsTimeMetrics).formatChanged();
                break;
            }
            default:
        }
        if (value != -1) {
            this.appSettings.modelPool.settingsTimeDateFormatChoice.setValue(value);
        }
    }
    
    public void updateBCCapabilities(final SBCCapabilities sbcCapabilities, final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateBCCapabilities");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721116, sbcCapabilities);
    }
    
    public void updateSIACapabilities(final SSIACapabilities ssiaCapabilities, final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateSIACapabilities");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721117, ssiaCapabilities);
    }
    
    public static void setMenuAvailableState(final ChoiceModelApp choiceModelApp, final int[] array, final int[] array2, final int n) {
        int n2 = 0;
        int n3 = 0;
        if (n == 0) {
            choiceModelApp.setValue(0);
            return;
        }
        for (int i = 0; i < array.length; ++i) {
            if (array[i] == array2[0]) {
                ++n2;
            }
            else if (array[i] == array2[2]) {
                ++n3;
            }
        }
        if (n2 == array.length) {
            choiceModelApp.setValue(0);
        }
        else if (n3 > 0) {
            choiceModelApp.setValue(1);
            choiceModelApp.setStatus(1);
        }
        else {
            choiceModelApp.setValue(1);
            choiceModelApp.setStatus(0);
        }
    }
    
    public void setMenuAvailableStateExtendedSK(final ChoiceModelApp choiceModelApp, final int[] array, final int[] array2, final int n) {
        int n2 = 0;
        int n3 = 0;
        if ((n & 0x1) == 0x0) {
            choiceModelApp.setValue(0);
            return;
        }
        for (int i = 0; i < array.length; ++i) {
            if (array[i] == array2[0]) {
                ++n2;
            }
            else if (array[i] == array2[2]) {
                ++n3;
            }
        }
        if (n2 == array.length) {
            choiceModelApp.setValue(0);
            choiceModelApp.setStatus(0);
        }
        else if (n3 > 0) {
            if ((n & 0x2) == 0x0) {
                if (this.clamp15On) {
                    if ((n & 0x4) == 0x0) {
                        if (CombiProcessor.speedBelowThreshold) {
                            choiceModelApp.setValue(1);
                            choiceModelApp.setStatus(1);
                        }
                        else {
                            choiceModelApp.setValue(1);
                            choiceModelApp.setStatus(0);
                        }
                    }
                    else {
                        choiceModelApp.setValue(1);
                        choiceModelApp.setStatus(1);
                    }
                }
                else {
                    choiceModelApp.setValue(1);
                    choiceModelApp.setStatus(0);
                }
            }
            else if ((n & 0x4) == 0x0) {
                if (CombiProcessor.speedBelowThreshold) {
                    choiceModelApp.setValue(1);
                    choiceModelApp.setStatus(1);
                }
                else {
                    choiceModelApp.setValue(1);
                    choiceModelApp.setStatus(0);
                }
            }
            else {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(1);
            }
        }
        else {
            choiceModelApp.setValue(1);
            choiceModelApp.setStatus(0);
        }
    }
    
    void updateTimeSourceAvailability() {
        this.appSettings.modelPool.radioClockChoice.setValue(this.lastSSettingsCapabilities.getClockSource() == 0 ? 0 : 1);
        final int gps = Math.min(this.lastSSettingsCapabilities.getClock(), this.appSettings.gpsClock.isSelectable() ? 2 : 1);
        this.setCapabilityState(this.appSettings.modelPool.timeSourceAvailabelChoice, Math.max(this.lastSSettingsCapabilities.getClockSource(), gps));
    }
    
    private void setCapabilityState(final ChoiceModelApp choiceModelApp, final int n) {
        switch (n) {
            case 2: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(1);
                break;
            }
            case 0: {
                choiceModelApp.setValue(0);
                choiceModelApp.setStatus(0);
                break;
            }
            case 1: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(0);
                break;
            }
            default:
        }
    }
    
    public void updateSettingsCapabilites(final SSettingsCapabilities lastSSettingsCapabilities, final int n) {
        if (CombiProcessor.DEBUG) {
            System.out.println("#####  updateSettingsCapabilites");
        }
        this.appSettings.logSettingsDSICombi.log(1000000, 721118, lastSSettingsCapabilities);
        if (n != 1) {
            this.appSettings.logSettingsDSICombi.log(1000000, 721011);
            return;
        }
        this.lastSSettingsCapabilities = lastSSettingsCapabilities;
        this.setCapabilityState(this.appSettings.modelPool.settingsUnitsDistanceAvailableChoice, lastSSettingsCapabilities.getDistanceUnit());
        this.setCapabilityState(this.appSettings.modelPool.settingsUnitsSpeedAvailableChoice, lastSSettingsCapabilities.getDistanceSpeedUnit());
        this.setCapabilityState(this.appSettings.modelPool.settingsUnitsTemperatureAvailableChoice, lastSSettingsCapabilities.getTemperatureUnit());
        this.setCapabilityState(this.appSettings.modelPool.settingsUnitsPressureAvailableChoice, lastSSettingsCapabilities.getPressureUnit());
        this.setCapabilityState(this.appSettings.modelPool.settingsUnitsConsumptionAvailableChoice, lastSSettingsCapabilities.getConsumptionUnit());
        this.setCapabilityState(this.appSettings.modelPool.settingsUnitsVolumeAvailableChoice, lastSSettingsCapabilities.getVolumeUnit());
        if ((this.carViewOptionCentralUnitMaster & 0x1) == 0x1) {
            final int[] capabilities = { lastSSettingsCapabilities.getDistanceUnit(), lastSSettingsCapabilities.getDistanceSpeedUnit(), lastSSettingsCapabilities.getTemperatureUnit(), lastSSettingsCapabilities.getPressureUnit(), lastSSettingsCapabilities.getConsumptionUnit(), lastSSettingsCapabilities.getVolumeUnit() };
            setMenuAvailableState(this.appSettings.modelPool.settingsUnitsAvailableChoice, capabilities, CombiProcessor.availableConstants, 1);
        }
        this.updateClockMenuEntryStates();
    }
    
    private void updateClockMenuEntryStates() {
        if (this.lastSSettingsCapabilities == null) {
            return;
        }
        if (this.clockSourceIndex != 0 || this.lastSSettingsCapabilities.getClock() != 2) {
            this.setCapabilityState(this.appSettings.modelPool.settingsTimeTimeAvailableChoice, this.lastSSettingsCapabilities.getClock());
        }
        if (this.clockSourceIndex != 0 || this.lastSSettingsCapabilities.getDate() != 2) {
            this.setCapabilityState(this.appSettings.modelPool.settingsTimeDateAvailableChoice, this.lastSSettingsCapabilities.getDate());
        }
        this.updateTimeSourceAvailability();
        this.setCapabilityState(this.appSettings.modelPool.settingsTimeTimeFormatAvailableChoice, this.lastSSettingsCapabilities.getClockFormat());
        this.setCapabilityState(this.appSettings.modelPool.settingsTimeDateFormatAvailableChoice, this.lastSSettingsCapabilities.getDateFormat());
        if ((this.carViewOptionClock & 0x1) == 0x1) {
            final int[] capabilities = { this.lastSSettingsCapabilities.getClock(), this.lastSSettingsCapabilities.getClockFormat(), this.lastSSettingsCapabilities.getClockSource(), this.lastSSettingsCapabilities.getDate(), this.lastSSettingsCapabilities.getDateFormat() };
            this.setMenuAvailableStateExtendedSK(this.timeSoftkeyAvailableChoice, capabilities, CombiProcessor.availableConstants, this.carViewOptionClock);
        }
    }
    
    public void updateBCDisplayMenueCapabilities(final SBCMenueDisplayCapabilities sbcMenueDisplayCapabilities, final int n) {
    }
    
    public void updateBCLangauge(final String s, final int n) {
    }
    
    public void updateClockDateByUserIsChanged(final boolean b, final int n) {
    }
    
    static {
        CombiProcessor.DEBUG = false;
        CombiProcessor.availableConstants = new int[] { 0, 1, 2 };
    }
}
