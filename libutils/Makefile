include $(TOPDIR)/rules.mk

PKG_NAME:=libutils
PKG_VERSION:=1.0
PKG_RELEASE:=1
PKG_LICENSE:=Apache-2.0
PKG_MAINTAINER:=rockbonze <rockbonze@163.com>

PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)-$(PKG_VERSION)

include $(INCLUDE_DIR)/package.mk

define Package/libutils
  SECTION:=libs
  CATEGORY:=Libraries
  TITLE:=Common utility helper library
  DEPENDS:=+libuci
  ABI_VERSION:=1
endef

define Package/libutils/description
	Common shared utility library for application packages.
endef

define Build/Prepare
	$(call Build/Prepare/Default)
	$(INSTALL_DIR) $(PKG_BUILD_DIR)
	$(CP) ./src/Makefile $(PKG_BUILD_DIR)/
	$(CP) ./src/*.c $(PKG_BUILD_DIR)/
	$(CP) ./src/*.h $(PKG_BUILD_DIR)/
endef

define Build/Compile
	$(MAKE) -C $(PKG_BUILD_DIR) \
		STAGING_DIR="$(STAGING_DIR)" \
		CC="$(TARGET_CC)" \
		CFLAGS="$(TARGET_CFLAGS)" \
		LDFLAGS="$(TARGET_LDFLAGS)"
endef

define Build/InstallDev
	$(INSTALL_DIR) $(1)/usr/include/libutils
	$(INSTALL_DATA) $(PKG_BUILD_DIR)/utils.h $(1)/usr/include/libutils/
	$(INSTALL_DATA) $(PKG_BUILD_DIR)/utils_log.h $(1)/usr/include/libutils/
	$(INSTALL_DATA) $(PKG_BUILD_DIR)/utils_time.h $(1)/usr/include/libutils/
	$(INSTALL_DATA) $(PKG_BUILD_DIR)/utils_uci.h $(1)/usr/include/libutils/
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_BUILD_DIR)/libutils.so* $(1)/usr/lib/
endef

define Package/libutils/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_BUILD_DIR)/libutils.so.* $(1)/usr/lib/
endef

$(eval $(call BuildPackage,libutils))
