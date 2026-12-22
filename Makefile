SHELL := bash
.SHELLFLAGS := -euo pipefail -c
.DELETE_ON_ERROR:
.SUFFIXES:
MAKEFLAGS += --no-builtin-rules --output-sync=target

FWS := $(patsubst layout/%.fw,%,$(wildcard layout/*.fw))
FW_GOAL := $(filter $(FWS),$(MAKECMDGOALS))
$(if $(word 2,$(FW_GOAL)),$(error one firmware at a time: $(FW_GOAL)))
ifneq ($(FW_GOAL),)
override FW := $(FW_GOAL)
endif
$(if $(filter $(FW),$(FWS)),,$(error name the firmware, one of: $(FWS) (make $(or $(firstword $(MAKECMDGOALS)),fw) hnav)))
include layout/$(FW).fw
O := $(FW_OUT)
FW_PKG ?= $(CURDIR)/$(FW_PKG_LINK)

COMPONENTS :=
TREES :=
$(foreach f,$(sort $(wildcard src/*/build.mk)) $(sort $(wildcard sdcard/*/build.mk)),\
    $(eval include $f)\
    $(foreach c,$(COMPONENTS),$(if $($c.dir),,$(eval $c.dir := $(patsubst %/,%,$(dir $f))))))
COMPONENTS := $(foreach c,$(COMPONENTS),$(if $(if $($c.fw),$(filter $(FW),$($c.fw)),y),$c))

QNX_PROGS := $(sort $(patsubst qnx/%/,%,$(dir $(wildcard qnx/*/*.c))))

files = $(subst $$,$$$$,$(shell find $1 -type f 2>/dev/null))
tools_of = $(sort $(wildcard $(shell grep -ho 'tools/[A-Za-z0-9_.-]*' $1 $(wildcard $(shell grep -o 'tools/[A-Za-z0-9_.-]*\.sh' $1)))))
VERIFIED = $(foreach c,$(COMPONENTS),$(if $($c.orig),$c))
orig = $(if $(filter sdcard/%,$($1.orig)),,$(FW_TREE))$($1.orig)
TOOLCHAIN := flake.nix flake.lock $(wildcard nix/* qnx/libgcc/* qnx/crt/* qnx/slog/*)

.DEFAULT_GOAL := all
.PHONY: all trees firmware fw release verify fw-verify clean list $(COMPONENTS) $(VERIFIED:%=%-verify) $(TREES:%=%.ref) $(QNX_PROGS:%=qnx-%)

FIRMWARE := firmware/$(word 2,$(shell head -1 $(FW_SUMS)))
reads_fw = $(shell grep -lqs 'firmware/' $1 && echo $(FIRMWARE))
fw_deps = $(if $(filter tools/fw.sh,$1),layout/$(FW).fw layout/$(FW).place)

define component
$1: $O/$1/$($1.out)
$O/$1/$($1.out): $(call files,$($1.dir) $($1.deps)) $(wildcard layout/$1.* layout/so/*) $(call tools_of,$($1.dir)/build.sh) $(call fw_deps,$(call tools_of,$($1.dir)/build.sh)) $(TOOLCHAIN) | $(call reads_fw,$($1.dir)/build.sh $(call tools_of,$($1.dir)/build.sh))
	$($1.dir)/build.sh $(CURDIR)/$O/$1 $(FW)
endef
$(foreach c,$(COMPONENTS),$(eval $(call component,$c)))

define verify
$1-verify: $O/$1/$($1.out)
	tools/verify.sh $$< $(call orig,$1) $(if $($1.differs),'$($1.differs)')
endef
$(foreach c,$(VERIFIED),$(eval $(call verify,$c)))

define tree
$1.ref: $O/$1.tree/$1.ref
$O/$1.tree/$1.ref: $(call files,src/$1) layout/$1.bodies $(call tools_of,tools/treebuild.sh) tools/treebuild.sh | $(FIRMWARE)
	tools/treebuild.sh $1 $(CURDIR)/$O/$1.tree
endef
$(foreach t,$(TREES),$(eval $(call tree,$t)))

define qnx
qnx-$1: $O/qnx-$1/$1
$O/qnx-$1/$1: $(wildcard qnx/$1/* qnx/*.S) qnx/build.sh
	qnx/build.sh $1 $(CURDIR)/$O/qnx-$1
endef
$(foreach p,$(QNX_PROGS),$(eval $(call qnx,$p)))

fw_of = $(patsubst ifs-root_41/%,ifs:%,$(filter ifs-root_41/%,$1))$(patsubst efs-system_41/%,efs:%,$(filter efs-system_41/%,$1))
FW_FILES := $(foreach c,$(VERIFIED),$(if $(call fw_of,$($c.orig)),$(call fw_of,$($c.orig))=$O/$c/$($c.out))) \
            $(foreach t,$(TREES),$(if $($t.tree.fw),$(word 1,$($t.tree.fw)):$(word 2,$($t.tree.fw))=$O/$t.tree/$t.ref)) \
            $(FW_EXTRA)

all: $(COMPONENTS)

.PHONY: $(FWS)
$(FW_GOAL): $(if $(filter-out $(FWS),$(MAKECMDGOALS)),,all)
	@:

trees: $(TREES:%=%.ref)

FW_INFO := efs+:etc/endgame.txt=$O/endgame/endgame.txt
.PHONY: $O/endgame/endgame.txt
$O/endgame/endgame.txt:
	tools/endgame_info.sh "$(FW_PKG)" $(CURDIR)/$O/endgame $(FW)

fw: $(foreach f,$(FW_FILES) $(FW_INFO),$(lastword $(subst =, ,$f))) $(FW_VERSION)
	tools/pack_fw.sh "$(FW_PKG)" $(CURDIR)/$O/fw $(FW) $(FW_FILES) $(FW_INFO)

ifeq ($(FW),hnav)
release: fw
	tools/release.sh "$(FW_PKG)" $O/fw/card $O/mmi3g-endgame-$(shell sed -n 's/^ifs-root=//p' version.txt).zip
else
release:
	@echo "no $(FW) release: it is not tested in a car yet, make fw $(FW) packs the card" >&2; exit 1
endif

firmware $(FIRMWARE):
	tools/unpack_fw.sh "$(FW_PKG)" $(CURDIR)/firmware $(FW)

verify: $(VERIFIED:%=%-verify)

FW_IMAGES := ifs=$(FW_MU)/ifs-root/41/default/ifs-root.ifs efs=$(FW_MU)/efs-system/41/default/efs-system.efs
fw_image = $(patsubst $(firstword $(subst :, ,$1))=%,%,$(filter $(firstword $(subst :, ,$1))=%,$(FW_IMAGES)))
FW_DIFFERS = $(sort $(foreach c,$(VERIFIED),$(if $($c.differs),$(if $(call fw_of,$($c.orig)),$(call fw_image,$(call fw_of,$($c.orig)))=$c)))\
                    $(foreach e,$(FW_CHANGED),$(call fw_image,$e)=config))

fw-verify: fw verify
	tools/fw_verify.sh $O/fw/card $(FW) $(FW_DIFFERS)

list:
	@echo "components: $(COMPONENTS)"
	@echo "verify:     $(VERIFIED:%=%-verify) fw-verify"
	@echo "trees:      $(TREES:%=%.ref)"
	@echo "qnx:        $(QNX_PROGS:%=qnx-%)"

clean:
	rm -rf $O

