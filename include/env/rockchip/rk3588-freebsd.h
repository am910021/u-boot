/* SPDX-License-Identifier: GPL-2.0+ */

#ifndef __ENV_ROCKCHIP_RK3588_FREEBSD_H
#define __ENV_ROCKCHIP_RK3588_FREEBSD_H

#if defined(CONFIG_SYS_SPI_U_BOOT_OFFS) && CONFIG_SYS_SPI_U_BOOT_OFFS == 0x200000 && \
    defined(CONFIG_RK3588_FREEBSD_SPI_LAYOUT_MIB) && CONFIG_RK3588_FREEBSD_SPI_LAYOUT_MIB == 32
#define RK3588_LOGO_LBA "0xe000"
#define RK3588_LOGO_OFFSET "0x1c00000"
#else
#define RK3588_LOGO_LBA "0x6000"
#define RK3588_LOGO_OFFSET "0xc00000"
#endif

#ifdef CONFIG_RK3588_FREEBSD_SHOW_LOGO
#define RK3588_FREEBSD_LOGO_SETTING	"logo_enable=1\0"
#else
#define RK3588_FREEBSD_LOGO_SETTING	"logo_enable=0\0"
#endif

#ifdef CONFIG_RK3588_FREEBSD_BOOT
#define RK3588_FREEBSD_ENV_SETTINGS \
	"bootdelay=0\0" \
	"bootmenu_title=*** RK3588 U-Boot Boot Menu ***\0" \
	"bootmenu_delay=3\0" \
	"logo_delay=0\0" \
	"default_boot=auto\0" \
	"uboot_watchdog_enable=0\0" \
	"uboot_watchdog_timeout=60\0" \
	"freebsd_loader=/EFI/FreeBSD/loader.efi\0" \
	"dtb_esp_path=/dtb/os.dtb\0" \
	"boot_entry_target=" \
		"if test \"${boot_entry_type}\" = \"efi\"; then " \
			"setenv freebsd_iface ${boot_entry_iface}; " \
			"setenv freebsd_devpart ${boot_entry_devpart}; " \
			"setenv freebsd_loader ${boot_entry_path}; " \
			"run boot_freebsd_target; " \
		"elif test \"${boot_entry_type}\" = \"extlinux\"; then " \
			"sysboot ${boot_entry_iface} ${boot_entry_devpart} any " \
				"${scriptaddr} ${boot_entry_path}; " \
		"fi; echo \"Boot entry failed\"\0" \
	RK3588_FREEBSD_LOGO_SETTING \
	"load_logo_mmc=" \
		"if mmc dev ${logo_mmcdev}; then " \
			"if mmc read ${loadaddr} " RK3588_LOGO_LBA " 0x2000; then " \
				"setenv logo_loaded 1; " \
			"fi; " \
		"fi\0" \
	"show_logo=" \
		"setenv logo_loaded 0; " \
		"if test \"${rk_boot_storage}\" = \"9\"; then " \
			"if sf probe && sf read ${loadaddr} " RK3588_LOGO_OFFSET " 0x400000; then " \
				"setenv logo_loaded 1; " \
			"fi; " \
		"elif test \"${rk_boot_storage}\" = \"1\"; then " \
			"setenv logo_mmcdev 0; run load_logo_mmc; " \
		"else " \
			"setenv logo_mmcdev 1; run load_logo_mmc; " \
			"if test \"${logo_loaded}\" != \"1\"; then " \
				"setenv logo_mmcdev 0; run load_logo_mmc; " \
			"fi; " \
		"fi; " \
		"if test \"${logo_loaded}\" = \"1\"; then " \
			"if bmp display ${loadaddr} m m; then " \
				"sleep ${logo_delay}; " \
			"fi; " \
		"fi; " \
		"setenv logo_loaded; setenv logo_mmcdev\0" \
	"boot_freebsd_target=" \
		"echo \"Trying FreeBSD from ${freebsd_iface} " \
			"${freebsd_devpart}\"; " \
		"if rk3588dtb ${freebsd_iface} ${freebsd_devpart}; then " \
			"fdt addr ${fdt_addr_r}; " \
			"fdt resize 1000; " \
			"fdt set /chosen freebsd,boot-targets " \
				"\"${boot_menu_targets}\"; " \
			"fdt set /chosen freebsd,boot-target " \
				"\"${freebsd_iface}${freebsd_devpart}\"; " \
			"fdt set /chosen freebsd,boot-entry-mode " \
				"\"${boot_entry_mode}\"; " \
			"fdt set /chosen freebsd,uboot-watchdog-enabled " \
				"\"${uboot_watchdog_active}\"; " \
			"fdt set /chosen freebsd,uboot-watchdog-timeout " \
				"\"${uboot_watchdog_timeout}\"; " \
			"if test -n \"${uboot_firmware_compat}\"; then " \
				"fdt set /chosen freebsd,uboot-firmware-compat " \
					"\"${uboot_firmware_compat}\"; " \
				"fdt set /chosen freebsd,uboot-firmware-size " \
					"\"${uboot_firmware_size}\"; " \
				"fdt set /chosen freebsd,uboot-firmware-storage " \
					"\"${uboot_firmware_storage}\"; " \
			"fi; " \
			"if load ${freebsd_iface} ${freebsd_devpart} " \
					"${kernel_addr_r} ${freebsd_loader}; then " \
				"bootefi ${kernel_addr_r} ${fdt_addr_r}; " \
			"fi; " \
		"fi; echo \"FreeBSD boot failed\"\0" \
	"fallback_menu=" \
		"freebsdboot; " \
		"echo \"Default target: ${default_boot}\"; " \
		"bootmenu ${bootmenu_delay}\0" \
	"bootcmd=" \
		"if test \"${logo_enable}\" = \"1\"; then run show_logo; fi; " \
		"setenv stdout serial,vidconsole; " \
		"setenv stderr serial,vidconsole; " \
		"run fallback_menu\0"
#else
#define RK3588_FREEBSD_ENV_SETTINGS
#endif

#endif
