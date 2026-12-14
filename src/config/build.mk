COMPONENTS += config
config.out := lsd.sh
FW_EXTRA += ifs:mnt/ifs-root/usr/bin/PSSBSSProcess.sh=$O/config/PSSBSSProcess.sh \
            efs:lsd/lsd.sh=$O/config/lsd.sh \
            efs:mme/db/mme_data.sql=$O/config/mme_data.sql \
            efs+:etc/pss.cfg=$O/config/pss.cfg \
            efs+:etc/pss_aac.cfg=$O/config/pss_aac.cfg \
            efs+:engdefs/A2DP.esd=$O/config/A2DP.esd \
            efs+:scripts/a2dp_aac_on.sh=$O/config/a2dp_aac_on.sh \
            efs+:scripts/a2dp_aac_off.sh=$O/config/a2dp_aac_off.sh \
            efs+:engdefs/NavMaps.esd=$O/config/NavMaps.esd \
            efs+:scripts/navmaps_on.sh=$O/config/navmaps_on.sh \
            efs+:scripts/navmaps_off.sh=$O/config/navmaps_off.sh \
            efs+:bin/vdev-logvolmgr=$O/config/vdev-logvolmgr \
            ifs:mnt/ifs-root/usr/bin/vdev-logvolmgr=$O/config/vdev-logvolmgr.sh \
            ifs:mnt/ifs-root/etc/version/ifs-root-version.txt=$O/config/ifs-root-version.txt \
            efs:etc/version/efs-system-version.txt=$O/config/efs-system-version.txt \
            efs:etc/version/MainUnit-version.txt=$O/config/MainUnit-version.txt
config.deps := version.txt
$(addprefix $O/config/,PSSBSSProcess.sh mme_data.sql pss.cfg pss_aac.cfg A2DP.esd a2dp_aac_on.sh a2dp_aac_off.sh NavMaps.esd navmaps_on.sh navmaps_off.sh vdev-logvolmgr vdev-logvolmgr.sh ifs-root-version.txt efs-system-version.txt MainUnit-version.txt): $O/config/lsd.sh ;
