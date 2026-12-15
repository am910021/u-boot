// SPDX-License-Identifier: GPL-2.0+

#include <command.h>
#include <env.h>
#include <fs.h>
#include <mapmem.h>
#include <linux/libfdt.h>
#include <linux/sizes.h>
#include <linux/string.h>

#ifdef RK3588_OS_DTB
asm(".pushsection .rodata\n"
    ".balign 8\n"
    "rk3588_os_dtb_start:\n"
    ".incbin \"" RK3588_OS_DTB "\"\n"
    "rk3588_os_dtb_end:\n"
    ".popsection\n");
extern const char rk3588_os_dtb_start[], rk3588_os_dtb_end[];
#endif

static int load_os_dtb(const char *ifname, const char *devpart)
{
	const char *paths[] = { env_get("dtb_esp_path") ?: "/dtb/os.dtb",
				"/dtb/freebsd.dtb" };
	ulong addr = env_get_hex("fdt_addr_r", 0);
	size_t limit = SZ_1M;
	void *fdt;
	loff_t size, read;
	int i, ret = CMD_RET_FAILURE;
#ifdef RK3588_OS_DTB
	const char *loader = env_get("freebsd_loader");
#endif

	if (!addr)
		return CMD_RET_FAILURE;
	fdt = map_sysmem(addr, limit);
	for (i = 0; i < ARRAY_SIZE(paths); i++) {
		if (!paths[i] || fs_set_blk_dev(ifname, devpart, FS_TYPE_ANY) ||
		    fs_size(paths[i], &size) || size < (loff_t)sizeof(struct fdt_header) ||
		    size > limit - SZ_4K ||
		    fs_set_blk_dev(ifname, devpart, FS_TYPE_ANY) ||
		    fs_read(paths[i], addr, 0, size, &read) || read != size)
			continue;
		if (!fdt_check_full(fdt, size)) {
			printf("Using OS DTB from ESP: %s\n", paths[i]);
			ret = CMD_RET_SUCCESS;
			goto out;
		}
		printf("Ignoring invalid OS DTB: %s\n", paths[i]);
	}

#ifdef RK3588_OS_DTB
	size = (uintptr_t)rk3588_os_dtb_end - (uintptr_t)rk3588_os_dtb_start;
	if (loader && !strcasecmp(loader, "/EFI/FreeBSD/loader.efi") &&
	    size <= limit - SZ_4K && !fdt_check_full(rk3588_os_dtb_start, size)) {
		memcpy(fdt, rk3588_os_dtb_start, size);
		puts("Using built-in OS DTB\n");
		ret = CMD_RET_SUCCESS;
	}
#endif
out:
	unmap_sysmem(fdt);
	return ret;
}

static int do_rk3588dtb(struct cmd_tbl *cmdtp, int flag, int argc,
			char *const argv[])
{
	if (argc != 3)
		return CMD_RET_USAGE;

	return load_os_dtb(argv[1], argv[2]);
}

U_BOOT_CMD(rk3588dtb, 3, 0, do_rk3588dtb, "load an RK3588 OS device tree",
	   "<interface> <dev:partition>");
