COMPONENTS += config
config.out := lsd.sh
config.fw := hnav
ifneq ($(filter $(FW),$(config.fw)),)
FW_EXTRA += ifs:mnt/ifs-root/usr/bin/PSSBSSProcess.sh=$O/config/PSSBSSProcess.sh \
            efs:lsd/lsd.sh=$O/config/lsd.sh \
            efs:mme/db/mme_data.sql=$O/config/mme_data.sql \
            efs+:etc/pss.cfg=$O/config/pss.cfg \
            efs+:etc/pss_aac.cfg=$O/config/pss_aac.cfg \
            efs+:etc/pss_mon.cfg=$O/config/pss_mon.cfg \
            efs+:etc/pss_aac_mon.cfg=$O/config/pss_aac_mon.cfg \
            efs+:bin/vdev-logvolmgr=$O/config/vdev-logvolmgr \
            efs+:etc/endgame-qr.png=$O/config/endgame-qr.png \
            ifs:mnt/ifs-root/usr/bin/vdev-logvolmgr=$O/config/vdev-logvolmgr.sh \
            ifs:mnt/ifs-root/etc/version/ifs-root-version.txt=$O/config/ifs-root-version.txt \
            efs:etc/version/efs-system-version.txt=$O/config/efs-system-version.txt \
            efs:etc/version/MainUnit-version.txt=$O/config/MainUnit-version.txt
endif
config.deps := version.txt
$(addprefix $O/config/,PSSBSSProcess.sh mme_data.sql pss.cfg pss_aac.cfg pss_mon.cfg pss_aac_mon.cfg endgame-qr.png vdev-logvolmgr vdev-logvolmgr.sh ifs-root-version.txt efs-system-version.txt MainUnit-version.txt): $O/config/lsd.sh ;
