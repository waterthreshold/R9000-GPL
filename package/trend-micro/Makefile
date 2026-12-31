# 
# Copyright (C) 2014 Delta Networks Inc.
#

include $(TOPDIR)/rules.mk

PKG_NAME:=trend-micro
PKG_RELEASE:=1

PKG_BUILD_DIR := $(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk

define Package/trend-micro
  CATEGORY:=Bigfoot
  TITLE:=trend micro script and configure files 
endef

define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./src/* $(PKG_BUILD_DIR)/
endef

define Build/Compile
endef

define Build/Install
	$(RSTRIP) $(PKG_BUILD_DIR)/priority
	$(RSTRIP) $(PKG_BUILD_DIR)/R9000/TM/*
	$(RSTRIP) $(PKG_BUILD_DIR)/R9000/tm_key/*
	$(RSTRIP) $(PKG_BUILD_DIR)/R9000/tm_pattern/*
	chmod 0755 $(PKG_BUILD_DIR)/priority
	chmod 0755 $(PKG_BUILD_DIR)/R9000/TM/*
	chmod 0755 $(PKG_BUILD_DIR)/R9000/tm_key/*
	chmod 0755 $(PKG_BUILD_DIR)/R9000/tm_pattern/*
endef

define Package/trend-micro/install
	install -d -m0755 $(BUILD_DIR)/iQoS/R9000/TM
	$(CP) $(PKG_BUILD_DIR)/R9000/TM/* $(BUILD_DIR)/iQoS/R9000/TM
	$(CP) $(PKG_BUILD_DIR)/priority $(BUILD_DIR)/iQoS/R9000/TM/
	install -d -m0755 $(BUILD_DIR)/iQoS/R9000/tm_key
	$(CP) $(PKG_BUILD_DIR)/R9000/tm_key/* $(BUILD_DIR)/iQoS/R9000/tm_key
	install -d -m0755 $(BUILD_DIR)/iQoS/R9000/tm_pattern
	$(CP) $(PKG_BUILD_DIR)/R9000/tm_pattern/* $(BUILD_DIR)/iQoS/R9000/tm_pattern
endef

$(eval $(call BuildPackage,trend-micro))
