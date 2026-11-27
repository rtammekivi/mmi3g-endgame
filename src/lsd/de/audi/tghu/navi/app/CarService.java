// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app;

import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.ETCSetDemoMode;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SpeedThresholdListener;

public class CarService implements SpeedThresholdListener
{
    private static CarService carService;
    private LogChannel mLogChannel;
    private boolean moving;
    
    private CarService() {
        this.moving = false;
        this.mLogChannel = Framework.getLogChannel("App.Navi.Main");
        SysApp.getInstance().registerCallback(this, 1);
    }
    
    public static CarService getInstance() {
        if (CarService.carService == null) {
            CarService.carService = new CarService();
        }
        return CarService.carService;
    }
    
    public void exceedsUpperThreshold() {
        this.mLogChannel.log(10000000, 262359);
        this.moving = true;
        MapInterface.GetInstance().setCarIsMoving(true);
        if (DSIResponseContainer.getInstance().isEtcDemoMode()) {
            final CommandList list = new CommandList(1);
            list.add(new ETCSetDemoMode(false));
            if (DSIResponseContainer.getInstance().isRgActive()) {
                list.add(new RGStopGuidanceCommand());
                list.add(new Command("CarService.exceedsUpperThreshold") {
                    public void execute() {
                        Command.logChannel.log(10000000, "CarService.exceedsUpperThreshold#execute() - jump to NDF");
                        Framework.getHMIService().fireSMEvent(0, 1005);
                        this.getCommandList().commandFinished();
                    }
                });
            }
            list.execute("CarService#exceedsUpperThreshold");
        }
    }
    
    public void belowLowerThreshold() {
        this.mLogChannel.log(10000000, 262360);
        this.moving = false;
        MapInterface.GetInstance().setCarIsMoving(false);
    }
    
    public boolean isCarMoving() {
        return this.moving;
    }
    
    static {
        CarService.carService = null;
    }
}
