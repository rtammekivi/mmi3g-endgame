/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.interapp.icon.RenderingInfoProvider;
import de.audi.atip.interapp.maptmc.MapService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.sysapp.NaviProgressMap;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.navi.app.CarService;
import de.audi.tghu.navi.app.CarServiceDSIListener;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.InterAppService;
import de.audi.tghu.navi.app.NavInfoListener;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.NavigationStartup;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.StreetListListener;
import de.audi.tghu.navi.app.audio.AudioStateMachine;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.ETCSetMetricSystemCommand;
import de.audi.tghu.navi.app.command.HandleClockAdjustedCommand;
import de.audi.tghu.navi.app.command.HandleRenderingInfoProviderCommand;
import de.audi.tghu.navi.app.command.HandleRouteCommand;
import de.audi.tghu.navi.app.command.LISPCancelSpellerCommand;
import de.audi.tghu.navi.app.command.LoadPersistencyCommand;
import de.audi.tghu.navi.app.command.NotifyNavStateOfOperationCommand;
import de.audi.tghu.navi.app.command.NotifyRestCommand;
import de.audi.tghu.navi.app.command.ReenterNDFCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.command.SetLDCommand;
import de.audi.tghu.navi.app.command.SetLanguageCommand;
import de.audi.tghu.navi.app.command.SetNotificationCommand;
import de.audi.tghu.navi.app.db.DatabaseUpdateManager;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;
import de.audi.tghu.navi.app.guidance.ClusterService;
import de.audi.tghu.navi.app.guidance.DetourHandler;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.AddressInputScreenHelper;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.poi.POICategoryManager;
import de.audi.tghu.navi.app.poi.PetrolStationService;
import de.audi.tghu.navi.app.poi.google.GoogleSearchListener;
import de.audi.tghu.navi.app.sds.NaviSDSHandler;
import de.audi.tghu.navi.app.sds.NaviSDSProxy;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.carservice.DSICarService;
import org.dsi.ifc.mapviewer.DSIMapViewer;
import org.dsi.ifc.mapviewer.DSIMapViewerListener;
import org.dsi.ifc.navigation.DSINavigation;

public final class Navigation
implements PowerEventListener,
HMIApplication,
I18NTarget {
    public static final int MODULE_ID = 4;
    private static Navigation instance = null;
    private static final NaviModelBank modelBank = new NaviModelBank();
    private static final LogChannel mainLogChannel = Framework.getLogChannel("App.Navi.Main");
    private static final LogChannel dsiLogChannel = Framework.getLogChannel("App.Navi.DSI");
    private static final LogChannel sdsLogChannel = Framework.getLogChannel("App.Navi.SDS");
    private static final LogChannel plfLogChannel = Framework.getLogChannel("App.Navi.PLF");
    private static final LogChannel audioLogChannel = Framework.getLogChannel("App.Navi.Audio");
    private static final LogChannel guidanceLogChannel = Framework.getLogChannel("App.Navi.Guidance");
    private static final LogChannel benchmarkLogChannel = Framework.getLogChannel("Ext.Benchmark");
    private CarServiceDSIListener dsiCarServiceListener;
    private DSINavigation mDSINav;
    private RenderingInfoProvider renderingInfoProvider;
    private InterAppService interAppService;

    private Navigation() {
        Navigation.getLogChannel().log(10000000, 262322);
        OperationManager.getInstance().setNavigationInitialized(false);
        AddressInputScreenHelper.getInstance();
        HMIListenerManager.getInstance();
        NavInfoListener.getInstance();
        StreetListListener.getInstance();
        DetourHandler.getInstance();
        GoogleSearchListener.getInstance();
        AudioStateMachine.getInstance();
        AddressInputManager.getInstance();
        ClusterService.getInstance();
        CarService.getInstance();
        DatabaseUpdateManager.getInstance();
        this.dsiCarServiceListener = new CarServiceDSIListener();
        benchmarkLogChannel.log(1000000, "Navigation#Navigation - construction finished");
    }

    public static Navigation getInstance() {
        if (instance == null) {
            instance = new Navigation();
        }
        return instance;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void setDSINav(DSINavigation dSINavigation) {
        Navigation.getBenchmarkLogChannel().log(100000, 262326);
        Navigation.getLogChannel().log(1000000, 262327, (Object)dSINavigation);
        OperationManager.getInstance().taskCompleted(NaviProgressMap.TASK_NAV_DSI_REGISTERED);
        if (dSINavigation == null && this.mDSINav != null) {
            try {
                Navigation.getDSILogChannel().log(10000000, 262328);
                this.mDSINav.clearNotification(NavigationDSIListener.getInstance());
            }
            catch (Exception exception) {
                Navigation.getLogChannel().log(1000, 262329, (Throwable)exception);
            }
            finally {
                DSIResponseContainer.getInstance().setNavstateOfOperation(0);
            }
        }
        this.mDSINav = dSINavigation;
        if (this.mDSINav != null) {
            CommandList commandList = new CommandList(0);
            commandList.add(new SetNotificationCommand(new short[]{58, 53}));
            commandList.add(new NotifyNavStateOfOperationCommand(true));
            commandList.add(new HandleRenderingInfoProviderCommand());
            commandList.add(new NotifyRestCommand());
            commandList.add(new ETCSetMetricSystemCommand(Util.getCurrentMetricsSystem()));
            commandList.add(new LISPCancelSpellerCommand());
            commandList.add(new HandleRouteCommand());
            commandList.add(new LoadPersistencyCommand());
            commandList.add(new Command("CheckRestartGuidance"){

                public void execute() {
                    OperationManager.getInstance().taskCompleted(NaviProgressMap.TASK_NAV_ROUTEHANDLING_DONE);
                    CommandList commandList = new CommandList();
                    boolean bl = HMIListenerManager.getInstance().getGuidanceListener().isSavedRGActive();
                    if (bl) {
                        commandList.add(new HandleClockAdjustedCommand());
                        commandList.add(new Command("evaluateGuidanceStatus"){

                            public void execute() {
                                CommandList commandList = HMIListenerManager.getInstance().getGuidanceListener().evaluateGuidanceStatus();
                                if (commandList == null) {
                                    Command.logChannel.log(10000000, "Navigation.evaluateGuidanceStatus#execute() - restart not necessary, check whether map was lastmode");
                                    commandList = NavigationStartup.getInstance().evaluateLastmodeMap();
                                }
                                this.getCommandList().commandFinishedWithPostSequence(commandList);
                            }
                        });
                    } else {
                        commandList.add(NavigationStartup.getInstance().evaluateLastmodeMap());
                    }
                    this.getCommandList().commandFinishedWithPostSequence(commandList);
                }
            });
            commandList.add(new Command("setNavigationInitialized"){

                public void execute() {
                    OperationManager.getInstance().taskCompleted(NaviProgressMap.TASK_NAV_INIT_DONE);
                    OperationManager.getInstance().setNavigationInitialized(true);
                    this.getCommandList().commandFinished();
                }
            });
            commandList.add(new Command("checkPendingEvents"){

                public void execute() {
                    CommandList commandList = HMIListenerManager.getInstance().getGuidanceListener().restartRouteGuidance();
                    PetrolStationService.getInstance().checkPendingEvents();
                    this.getCommandList().commandFinishedWithPostSequence(commandList);
                }
            });
            commandList.execute("Navigation#setDSINav");
        } else {
            OperationManager.getInstance().setNavigationInitialized(false);
        }
    }

    void setDSINavMap(DSIMapViewer dSIMapViewer) {
        Navigation.getLogChannel().log(10000000, 262330, (Object)dSIMapViewer);
        MapInterface.GetInstance().setDSIMapViewer(dSIMapViewer);
    }

    void setDSICarService(DSICarService dSICarService) {
        Navigation.getLogChannel().log(10000000, 262331, (Object)dSICarService);
        this.dsiCarServiceListener.setDSI(dSICarService);
    }

    public DSINavigation getDSINav() {
        if (this.mDSINav == null) {
            Navigation.getLogChannel().log(10000, 262332);
            return null;
        }
        return this.mDSINav;
    }

    public static LogChannel getLogChannel() {
        return mainLogChannel;
    }

    public static LogChannel getSDSLogChannel() {
        return sdsLogChannel;
    }

    public static LogChannel getAudioLogChannel() {
        return audioLogChannel;
    }

    public static LogChannel getGuidanceLogChannel() {
        return guidanceLogChannel;
    }

    public static LogChannel getPLFLogChannel() {
        return plfLogChannel;
    }

    public static LogChannel getDSILogChannel() {
        return dsiLogChannel;
    }

    public static LogChannel getBenchmarkLogChannel() {
        return benchmarkLogChannel;
    }

    public DSIMapViewerListener getMapViewerListener() {
        return MapInterface.GetInstance().getDSIListener();
    }

    public MapService getTMCMap() {
        return MapInterface.GetInstance().getTMCMap();
    }

    public static NaviModelBank getModelBank() {
        return modelBank;
    }

    static void handleDSIException(Exception exception, String string) {
        Navigation.getLogChannel().log(10000, 262333, (Object)exception, (Object)string);
        int n = 10000;
        if (exception instanceof DSIFatalException) {
            n = 1000;
        }
        Navigation.getLogChannel().log(n, 262334, (Object)string, (Throwable)exception);
    }

    public static void handleDSIException(Exception exception) {
        Navigation.getLogChannel().log(10000, 262335, (Object)exception.getMessage());
        Navigation.handleDSIException(exception, exception.getMessage());
    }

    public static void fireModelEvent(int n) {
        Navigation.getLogChannel().log(10000000, 262336, (long)n);
        HMIModel hMIModel = modelBank.getModel(n);
        if (hMIModel != null) {
            hMIModel.fireEvent(0);
        } else {
            Navigation.getLogChannel().log(10000, 262337, (long)n);
        }
    }

    public int getId() {
        return 4;
    }

    public HMIModel getModel(int n) {
        return modelBank.getModel(n);
    }

    public HMIModel[] getModels() {
        int[] nArray = modelBank.getAllModelIds();
        HMIModel[] hMIModelArray = new HMIModel[nArray.length];
        for (int i = 0; i < nArray.length; ++i) {
            hMIModelArray[i] = modelBank.getModel(nArray[i]);
        }
        return hMIModelArray;
    }

    public ButtonModelGUI getVirtualButton(int n) {
        Navigation.getLogChannel().log(10000000, 262338);
        if (n == 6) {
            return (ButtonModelGUI)((Object)Navigation.modelBank.mflVolumeButton);
        }
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        Navigation.getLogChannel().log(10000000, 262339);
        return new ButtonModelGUI[]{(ButtonModelGUI)((Object)Navigation.modelBank.mflVolumeButton)};
    }

    public void popupVisible(int n) {
        Navigation.getLogChannel().log(10000000, 262340, (long)n);
        if (n == 40001) {
            HMIListenerManager.getInstance().getPetrolStationHMIListener().popupFuelWarningVisible();
        }
        if (n == 40002) {
            MapInterface.GetInstance().enterRCCIPopup();
        }
    }

    public void popupHidden(int n) {
        Navigation.getLogChannel().log(10000000, 262341, (long)n);
        if (n == 40002) {
            MapInterface.GetInstance().exitRCCIPopup();
        }
    }

    public void popupRemoved(int n) {
        Navigation.getLogChannel().log(10000000, 262342, (long)n);
    }

    public void screenVisible(int n) {
        Navigation.getLogChannel().log(10000000, 262343, (long)n);
        MapInterface.GetInstance().screenVisible();
    }

    public void screenHidden(int n) {
        Navigation.getLogChannel().log(10000000, 262344, (long)n);
        MapInterface.GetInstance().screenHidden();
    }

    public void processPowerEvent(int n) {
        Navigation.getLogChannel().log(10000000, 262345, (long)n);
        if (n == 3) {
            HMIListenerManager.getInstance().getGuidanceListener().setPowerEvent(n);
        }
    }

    public void setLanguage(int n) {
        Navigation.getLogChannel().log(10000000, 262346, (long)n);
        if (n == 1 && SysConst.getSysConst(29) == 1) {
            n = 8;
        }
        String string = I18NTarget.LANGUAGES[n].getCode();
        MapInterface.GetInstance().setLanguage(string);
        CommandList commandList = new CommandList(1);
        commandList.add(new SetLanguageCommand(string));
        if (RouteManager.getInstance().getCurrentRouteType() == 0) {
            commandList.add(AddressInputManager.getInstance().abortAddressInput(false));
            commandList.add(new RmMakeRoutePersistentCommand(RouteManager.getInstance().getCurrentRoute()));
            commandList.add(new ReenterNDFCommand());
            commandList.add(new SetLDCommand());
        } else {
            Navigation.getLogChannel().log(100000, 262347, (Object)RouteManager.getInstance().getCurrentRouteTypeString());
        }
        commandList.add(POICategoryManager.getInstance().languageChanged());
        commandList.execute("Navigation#setLanguage");
    }

    public NaviSDSHandler getSdsHandler() {
        return NaviSDSProxy.getInstance().getSDSHandler();
    }

    public CarServiceDSIListener getDsiCarServiceListener() {
        return this.dsiCarServiceListener;
    }

    public void showPopup(int n) {
        Navigation.getLogChannel().log(10000000, 262348, (long)n);
        Framework.getHMIService().showPopup(n);
    }

    public void removePopup(int n) {
        Navigation.getLogChannel().log(10000000, 262349, (long)n);
        Framework.getHMIService().removePopup(n);
    }

    public void fireSMEvent(int n, int n2) {
        Navigation.getLogChannel().log(10000000, 262350, (long)n, (long)n2);
        Framework.getHMIService().fireSMEvent(n, n2);
    }

    public void setRenderingInfoProvider(RenderingInfoProvider renderingInfoProvider) {
        this.renderingInfoProvider = renderingInfoProvider;
    }

    public RenderingInfoProvider getRenderingInfoProvider() {
        return this.renderingInfoProvider;
    }

    public void setInterAppService(InterAppService interAppService) {
        this.interAppService = interAppService;
    }

    public InterAppService getInterAppService() {
        return this.interAppService;
    }
}

