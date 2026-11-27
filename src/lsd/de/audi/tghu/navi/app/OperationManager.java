// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app;

import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.PosPosition;
import de.audi.tghu.navi.app.command.LoadPersistencyCommand;
import de.audi.tghu.navi.app.command.HandleRouteCommand;
import de.audi.tghu.navi.app.command.ReenterNDFCommand;
import de.audi.tghu.navi.app.command.LISPCancelSpellerCommand;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.NotifyRestCommand;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.navi.app.command.ext.Monitor;
import de.audi.atip.timer.Timer;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.TimerListener;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.navi.app.Navigation;

public class OperationManager implements ButtonListener, TimerListener
{
    public static final int CALIBRATED_MASK = 512;
    public static final String IGNORE_CALIBRATION = "IGNORE_CALIBRATION";
    public static final long DEBOUNCING_TIME = 3000L;
    public static final long NAV_INITIALIZED_TIME = 80000L;
    private static OperationManager operationManager;
    private LogChannel logChannel;
    private ChoiceModelApp initializationChoice;
    private ChoiceModelApp errorChoice;
    private ChoiceModelApp naviReady2navigateChoice;
    private Timer debouncer;
    private Timer initializationChecker;
    private boolean naviInitialized;
    private boolean mapInitialized;
    private boolean ignoreCalibration;
    private boolean calibrationAcknowledge;
    private boolean restartGuidanceOnFullyOp;
    private boolean diskerrorDetected;
    private Monitor recoveryMonitor;
    private int tmpErrorValue;
    private int tmpInitValue;
    private int tmpInitStatus;
    
    private OperationManager() {
        this.naviInitialized = false;
        this.mapInitialized = false;
        this.ignoreCalibration = false;
        this.calibrationAcknowledge = false;
        this.restartGuidanceOnFullyOp = false;
        this.diskerrorDetected = false;
        this.recoveryMonitor = new Monitor();
        this.logChannel = Navigation.getLogChannel();
        Navigation.getModelBank().naviNotCalibratedOKButton.setButtonListener(this);
        this.debouncer = new Timer("OPStateDebouncer", 3000L, false, this);
        this.initializationChecker = new Timer("NavInitializationChecker", 80000L, true, this);
        this.initializationChoice = Navigation.getModelBank().navInitializedChoice;
        this.errorChoice = Navigation.getModelBank().navErrorChoice;
        this.naviReady2navigateChoice = SysApp.getInstance().getModelBank().naviReady2navigateChoice;
        this.handleHMIOperationFailure();
        boolean bl = Boolean.getBoolean("IGNORE_CALIBRATION");
        this.setIgnoreCalibration(bl);
    }
    
    public static OperationManager getInstance() {
        if (OperationManager.operationManager == null) {
            OperationManager.operationManager = new OperationManager();
        }
        return OperationManager.operationManager;
    }
    
    public void setNavigationInitialized(final boolean naviInitialized) {
        Navigation.getBenchmarkLogChannel().log(100000, 262370, naviInitialized);
        this.logChannel.log(1000000, 262371, naviInitialized);
        this.naviInitialized = naviInitialized;
        this.updateOperationState();
    }
    
    public void setIgnoreCalibration(final boolean ignoreCalibration) {
        this.logChannel.log(1000000, 262372, ignoreCalibration);
        this.ignoreCalibration = ignoreCalibration;
        this.updateOperationState();
    }
    
    public void setMapInitialized(final boolean mapInitialized) {
        Navigation.getBenchmarkLogChannel().log(100000, 262373, mapInitialized);
        this.logChannel.log(1000000, 262374, mapInitialized);
        this.mapInitialized = mapInitialized;
        this.updateOperationState();
    }
    
    public boolean isMapInitialized() {
        return this.mapInitialized;
    }
    
    public void updateOperationState() {
        final int navstateOfOperation = DSIResponseContainer.getInstance().getNavstateOfOperation();
        if (navstateOfOperation == 0) {
            this.handleHMIOperationFailure();
        }
        else if (navstateOfOperation != 5) {
            this.handleNavstateOperationFailure(navstateOfOperation);
        }
        else if (this.diskerrorDetected) {
            this.handleHMIRecoveryState();
        }
        else if (!this.naviInitialized || !this.mapInitialized) {
            this.handleHMIOperationFailure();
        }
        else if (!this.ignoreCalibration && !this.isCalibrated() && !this.calibrationAcknowledge) {
            this.handleNotCalibratedFailure();
        }
        else {
            this.handleFullyOperableState();
        }
    }
    
    public boolean isFullyOperable() {
        return this.initializationChoice.getValue() == 1 && this.initializationChoice.getStatus() == 1;
    }
    
    public int getErrorState() {
        return this.errorChoice.getValue();
    }
    
    private void handleNavstateOperationFailure(final int n) {
        this.logChannel.log(1000000, 262375, n);
        if (n == 4) {
            this.logChannel.log(100000, "OperationManager#handleNavstateOperationFailure() - DISKREQUEST_DISKERROR detected!");
            this.diskerrorDetected = true;
            this.restartGuidanceOnFullyOp = false;
            NavigationDSIListener.getInstance().getQueue().abortExecution("DISKREQUEST_DISKERROR");
        }
        this.setOperationState(n, 0, 2);
    }
    
    private void handleHMIOperationFailure() {
        this.logChannel.log(1000000, 262376);
        this.setOperationState(0, 0, 0);
    }
    
    private void handleNotCalibratedFailure() {
        this.logChannel.log(1000000, 262377);
        this.setOperationState(0, -1, 1);
    }
    
    private void handleFullyOperableState() {
        this.logChannel.log(1000000, 262378);
        this.setOperationState(0, 1, 1);
    }
    
    private void handleHMIRecoveryState() {
        this.logChannel.log(1000000, "OperationManager#handleHMIRecoveryState() - naviInitialized: %1, mapInitialized: %2", this.naviInitialized, this.mapInitialized);
        this.setOperationState(0, 0, 2);
        synchronized (this) {
            if (!this.recoveryMonitor.isActive()) {
                this.logChannel.log(1000000, "OperationManager#handleHMIRecoveryState() - start recovery!");
                NavigationDSIListener.getInstance().getQueue().abortExecution("RECOVERY");
                final CommandList list = new CommandList();
                list.setMonitor(this.recoveryMonitor);
                list.add(AddressInputManager.getInstance().abortAddressInput(false));
                list.add(new NotifyRestCommand());
                list.add(new LISPCancelSpellerCommand());
                list.add(new ReenterNDFCommand());
                list.add(new HandleRouteCommand());
                list.add(new LoadPersistencyCommand());
                list.add(new Command("SignalRecovered") {
                    public void execute() {
                        Command.logChannel.log(10000000, "SignalRecovered#execute() - recovery finished!");
                        OperationManager.this.diskerrorDetected = false;
                        OperationManager.this.setNavigationInitialized(true);
                        this.getCommandList().commandFinished();
                    }
                });
                list.execute("OperationManager#handleHMIRecoveryState");
            }
            else {
                this.logChannel.log(1000000, "OperationManager#handleHMIRecoveryState() - recovery already running!");
            }
        }
    }
    
    private boolean isCalibrated() {
        PosPosition posPosition = DSIResponseContainer.getInstance().getSoPosPosition();
        boolean bl = false;
        if (posPosition != null) {
            int n = posPosition.getReliability();
            bl = (n & 0x200) == 512;
        }
        return bl;
    }
    
    public void checkInitialization(final boolean b) {
        final boolean running = this.initializationChecker.isRunning();
        this.logChannel.log(10000000, "OperationManager#checkInitialization( %1 ) - running: %2", b, running);
        if (b && !running) {
            this.initializationChecker.restart();
        }
        else if (!b && running) {
            this.initializationChecker.cancel();
        }
    }
    
    public String toString() {
        final int navstateOfOperation = DSIResponseContainer.getInstance().getNavstateOfOperation();
        final String etcConfigBase = DSIResponseContainer.getInstance().getEtcConfigBase();
        final int value = Navigation.getModelBank().navMediumChoice.getValue();
        final String language = DSIResponseContainer.getInstance().getLanguage();
        final StringBuffer sb = new StringBuffer();
        sb.append("NavstateOfOperation: ").append(navstateOfOperation).append('\n');
        sb.append("NaviInitialized: ").append(this.naviInitialized).append('\n');
        sb.append("MapInitialized: ").append(this.mapInitialized).append('\n');
        sb.append("Calibrated: ").append(this.isCalibrated()).append('\n');
        sb.append("IgnoreCalibration: ").append(this.ignoreCalibration).append('\n');
        sb.append("CalibrationAcknowledge: ").append(this.calibrationAcknowledge).append('\n');
        final PosPosition soPosPosition = DSIResponseContainer.getInstance().getSoPosPosition();
        if (soPosPosition != null) {
            sb.append("Reliability: ").append(soPosPosition.getReliability()).append('\n');
        }
        sb.append("EtcConfigBase: ").append(etcConfigBase).append(" MEDIUM_ID: ").append(value).append('\n');
        sb.append("NavMedia: ");
        Util.appendStringArray(sb, DSIResponseContainer.getInstance().getNavMedia());
        sb.append('\n');
        sb.append("Language: ").append(language).append('\n');
        sb.append("AvailableLanguages: ");
        Util.appendStringArray(sb, DSIResponseContainer.getInstance().getAvailableLanguages());
        sb.append('\n');
        sb.append(MapInterface.GetInstance().getStartupState());
        return sb.toString();
    }
    
    private synchronized void setOperationState(final int tmpErrorValue, final int tmpInitValue, final int tmpInitStatus) {
        this.logChannel.log(10000000, 262379, tmpErrorValue, tmpInitValue, tmpInitStatus);
        this.tmpErrorValue = tmpErrorValue;
        this.tmpInitValue = tmpInitValue;
        this.tmpInitStatus = tmpInitStatus;
        if (!this.debouncer.isRunning()) {
            this.refreshModels();
        }
        else {
            this.logChannel.log(1000000, 262380);
        }
    }
    
    private synchronized void refreshModels() {
        final int value = this.errorChoice.getValue();
        final int value2 = this.initializationChoice.getValue();
        final int status = this.initializationChoice.getStatus();
        if (value2 != this.tmpInitValue || status != this.tmpInitStatus || value != this.tmpErrorValue) {
            final boolean fullyOperable = this.isFullyOperable();
            this.errorChoice.setValue(this.tmpErrorValue);
            this.initializationChoice.setValue(this.tmpInitValue);
            Util.setModelStatus(this.initializationChoice, this.tmpInitStatus);
            final boolean fullyOperable2 = this.isFullyOperable();
            this.checkFullyOperableState(fullyOperable, fullyOperable2);
            this.naviReady2navigateChoice.setValue(fullyOperable2 ? 1 : 0);
            this.debouncer.restart();
            this.logChannel.log(1000000, 262381);
        }
        else {
            this.debouncer.cancel();
            this.logChannel.log(1000000, 262382);
        }
    }
    
    private void checkFullyOperableState(final boolean b, final boolean b2) {
        if (b != b2) {
            this.logChannel.log(10000000, "OperationManager#checkOperationState( %1, %2 ) - restartGuidanceOnFullyOp: %3", b, b2, this.restartGuidanceOnFullyOp);
            if (b2) {
                Navigation.getBenchmarkLogChannel().log(100000, "OperationManager#checkOperationState - navigation is operable");
                if (this.restartGuidanceOnFullyOp) {
                    this.restartGuidance();
                    this.restartGuidanceOnFullyOp = false;
                }
            }
            else {
                Navigation.getBenchmarkLogChannel().log(100000, "OperationManager#checkOperationState - navigation is no longer operable");
                if (DSIResponseContainer.getInstance().isRgActive()) {
                    this.stopGuidance();
                    this.restartGuidanceOnFullyOp = true;
                }
            }
        }
    }
    
    private void restartGuidance() {
        if (DSIResponseContainer.getInstance().isRgStopped()) {
            try {
                this.logChannel.log(10000000, "OperationManager#restartGuidance() - calling rgRestartGuidance()");
                Navigation.getInstance().getDSINav().rgRestartGuidance();
            }
            catch (final Exception ex) {
                Navigation.handleDSIException(ex);
            }
        }
        else {
            this.logChannel.log(100000, "OperationManager#restartGuidance() - guidance is not stopped! rgRestartGuidance was not called.");
        }
    }
    
    private void stopGuidance() {
        if (DSIResponseContainer.getInstance().isRgActive()) {
            try {
                this.logChannel.log(10000000, "OperationManager#stopGuidance() - calling rgStopGuidance()");
                Navigation.getInstance().getDSINav().rgStopGuidance();
            }
            catch (final Exception ex) {
                Navigation.handleDSIException(ex);
            }
        }
        else {
            this.logChannel.log(10000000, "OperationManager#stopGuidance() - guidance is not active!");
        }
    }
    
    public void taskCompleted(final int n) {
        Navigation.getBenchmarkLogChannel().log(10000000, "[Startup] OperationManager#taskCompleted( %1 )", n);
        SysApp.getInstance().getNavProgressMonitor().taskCompleted(n);
    }
    
    public void keyTyped(final int n) {
        if (n == 40606) {
            this.calibrationAcknowledge = true;
            this.debouncer.cancel();
            this.updateOperationState();
        }
    }
    
    public void keyPressed(final int n) {
    }
    
    public void keyReleased(final int n) {
    }
    
    public synchronized void fireTimer(final Timer timer) {
        this.logChannel.log(10000000, "OperationManager#fireTimer( %1 )", timer);
        if (timer == this.debouncer) {
            this.refreshModels();
        }
        else if (timer == this.initializationChecker && !this.isFullyOperable()) {
            final String string = this.toString();
            final String printStatus = NavigationDSIListener.getInstance().getQueue().printStatus();
            System.err.println("Navigation not initialized 80000ms after bundle AppNavi start!");
            System.err.println();
            System.err.println("Operation status:");
            System.err.println(string);
            System.err.println();
            System.err.println("Queue status:");
            System.err.println(printStatus);
            Navigation.getBenchmarkLogChannel().log(100000, "Navigation not initialized %1ms after bundle AppNavi start!", 80000L);
            Navigation.getBenchmarkLogChannel().log(100000, "Operation status: %1", string);
            Navigation.getBenchmarkLogChannel().log(100000, "Queue status: %1", printStatus);
        }
    }
    
    public void cancelTimer(final Timer timer) {
    }
}
