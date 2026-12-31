
include $(TOPDIR)/rules.mk

PKG_NAME:=qca-hostap
PKG_RELEASE:=1
PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk

PKG_GIT_DIR=hostap.git

define Package/qca-hostap
  SECTION:=QCA
  CATEGORY:=QCA Proprietary software
  TITLE:=Hostap authenticator
endef

define Package/qca-hostap/description
 This package contains the IEEE 802.1x/WPA/EAP/RADIUS Authenticator.
endef

define Build/Prepare
	$(CP) $(GIT_HOME)/hostap.git/* $(PKG_BUILD_DIR)/
endef

define Build/Compile
endef

define Package/qca-hostap/install
	$(INSTALL_DIR) $(1)/lib/wifi
	$(INSTALL_DATA) ./files/hostapd.sh $(1)/lib/wifi/hostapd.sh
	$(INSTALL_DATA) ./files/wpa_supplicant.sh $(1)/lib/wifi/wpa_supplicant.sh
	$(INSTALL_BIN) ./files/wps-hostapd-update-uci.sh $(1)/lib/wifi/wps-hostapd-update-uci
	$(INSTALL_DIR) $(1)/usr/sbin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/Binary/hostapd/hostapd $(1)/usr/sbin/
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/Binary/hostapd/hostapd_cli $(1)/usr/sbin/
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/Binary/wpa_supplicant/wpa_supplicant $(1)/usr/sbin/
	$(INSTALL_DIR) $(1)/etc/hotplug.d/button
	$(INSTALL_DATA) ./files/wps-hotplug.sh $(1)/etc/hotplug.d/button/50-wps
	$(INSTALL_DATA) ./files/wps-reset-hotplug.sh $(1)/etc/hotplug.d/button/51-wps-reset
	$(INSTALL_DATA) ./files/wps-extender-hotplug.sh $(1)/etc/hotplug.d/button/54-wps-extender
endef

$(eval $(call BuildPackage,qca-hostap))
