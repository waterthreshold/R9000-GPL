#
# Copyright(C) 2006-2019 OpenWrt.org
#
include $(TOPDIR)/rules.mk
PKG_NAME:=auto-detection-tz
PKG_VERSION:=1.0
PKG_RELEASE:=1.0

PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk

define Package/auto-detection-tz
    SECTION:=utils
    DEPENDS:=@TARGET_r9000 +datalib
    CATEGORY:=Base system
    TITLE:=auto-detection-tz
endef
define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./src/* $(PKG_BUILD_DIR)/
endef

define Build/Compile
endef

define Package/auto-detection-tz/description
	Auto Detection TimeZone
endef

define Package/auto-detection-tz/install
	$(INSTALL_DIR) $(1)/usr/sbin/
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/auto-detection-tz $(1)/usr/sbin/
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/files/auto-detection-tz.start $(1)/usr/sbin/adt_start
	$(INSTALL_DIR) $(1)/etc/init.d/
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/files/get_xCloud_MAXmind.sh $(1)/etc/init.d/
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/files/auto-detection-tz.init $(1)/etc/init.d/adt_init
endef

$(eval $(call BuildPackage,auto-detection-tz))
