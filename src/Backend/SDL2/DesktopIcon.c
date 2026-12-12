// Desktop launcher icon sync for Linux.
//
// SDL_SetWindowIcon has no effect on Wayland (the protocol has no window
// icon), and on X11 it only sets the per-window icon. The icon a dock or
// launcher actually shows comes from the .desktop entry matched by the
// application id. So on Linux we:
//   1. write the selected icon as a PNG into the hicolor icon theme,
//   2. install (once) a SoniCPort.desktop entry that references it.
// Both live under $XDG_DATA_HOME (default ~/.local/share).
//
// This file is compiled on every platform but does nothing outside desktop
// Linux; the PNG writer below is small and dependency-free (stored deflate).

#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "DesktopIcon.h"
#include "Render.h"

#if defined(__linux__) && !defined(__ANDROID__)

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

// --- tiny PNG writer (RGBA, filter 0, uncompressed deflate blocks) ----------

static uint32_t Crc32(const uint8_t *data, size_t len, uint32_t crc)
{
	static uint32_t table[256];
	static int ready;
	if (!ready)
	{
		for (uint32_t n = 0; n < 256; n++)
		{
			uint32_t c = n;
			for (int k = 0; k < 8; k++)
				c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
			table[n] = c;
		}
		ready = 1;
	}
	crc = ~crc;
	for (size_t i = 0; i < len; i++)
		crc = table[(crc ^ data[i]) & 0xFF] ^ (crc >> 8);
	return ~crc;
}

static uint32_t Adler32(const uint8_t *data, size_t len)
{
	uint32_t a = 1, b = 0;
	for (size_t i = 0; i < len; i++)
	{
		a = (a + data[i]) % 65521;
		b = (b + a) % 65521;
	}
	return (b << 16) | a;
}

static void PutBE32(uint8_t *p, uint32_t v)
{
	p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v;
}

static bool WriteChunk(FILE *f, const char type[4], const uint8_t *data, size_t len)
{
	uint8_t len_be[4];
	PutBE32(len_be, (uint32_t)len);
	if (fwrite(len_be, 1, 4, f) != 4) return false;
	uint32_t crc = Crc32((const uint8_t *)type, 4, 0);
	if (fwrite(type, 1, 4, f) != 4) return false;
	if (len && fwrite(data, 1, len, f) != len) return false;
	crc = Crc32(data, len, crc);
	uint8_t crc_be[4];
	PutBE32(crc_be, crc);
	return fwrite(crc_be, 1, 4, f) == 4;
}

static bool WritePng(const char *path, int w, int h, const uint8_t *rgba)
{
	FILE *f = fopen(path, "wb");
	if (!f) return false;

	static const uint8_t sig[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
	bool ok = fwrite(sig, 1, 8, f) == 8;

	// IHDR
	uint8_t ihdr[13];
	PutBE32(ihdr, (uint32_t)w);
	PutBE32(ihdr + 4, (uint32_t)h);
	ihdr[8] = 8;   // bit depth
	ihdr[9] = 6;   // color type RGBA
	ihdr[10] = ihdr[11] = ihdr[12] = 0;
	ok = ok && WriteChunk(f, "IHDR", ihdr, sizeof(ihdr));

	// Raw scanlines: filter byte 0 + row.
	size_t raw_len = (size_t)h * (1 + (size_t)w * 4);
	uint8_t *raw = malloc(raw_len);
	uint8_t *idat = malloc(2 + raw_len + raw_len / 65535 * 5 + 4 + 4);
	if (!raw || !idat) { free(raw); free(idat); fclose(f); return false; }
	for (int y = 0; y < h; y++)
	{
		uint8_t *dst = raw + (size_t)y * (1 + (size_t)w * 4);
		dst[0] = 0;
		memcpy(dst + 1, rgba + (size_t)y * w * 4, (size_t)w * 4);
	}

	// zlib stream: header, stored deflate blocks, adler32.
	size_t n = 0;
	idat[n++] = 0x78; idat[n++] = 0x01;
	size_t off = 0;
	while (off < raw_len)
	{
		size_t block = raw_len - off;
		if (block > 65535) block = 65535;
		idat[n++] = (off + block == raw_len) ? 1 : 0; // BFINAL, BTYPE=00
		idat[n++] = block & 0xFF;
		idat[n++] = (block >> 8) & 0xFF;
		idat[n++] = ~block & 0xFF;
		idat[n++] = (~block >> 8) & 0xFF;
		memcpy(idat + n, raw + off, block);
		n += block;
		off += block;
	}
	PutBE32(idat + n, Adler32(raw, raw_len));
	n += 4;

	ok = ok && WriteChunk(f, "IDAT", idat, n);
	ok = ok && WriteChunk(f, "IEND", NULL, 0);
	free(raw); free(idat);
	ok = (fclose(f) == 0) && ok;
	return ok;
}

// --- paths / install -------------------------------------------------------

static bool MkdirAll(const char *path)
{
	char tmp[512];
	size_t len = strlen(path);
	if (len >= sizeof(tmp)) return false;
	memcpy(tmp, path, len + 1);
	for (char *p = tmp + 1; *p; p++)
	{
		if (*p == '/')
		{
			*p = '\0';
			mkdir(tmp, 0755);
			*p = '/';
		}
	}
	return mkdir(tmp, 0755) == 0 || access(tmp, W_OK) == 0;
}

static const char *DataHome(char *buf, size_t size)
{
	const char *xdg = getenv("XDG_DATA_HOME");
	if (xdg && xdg[0])
	{
		snprintf(buf, size, "%s", xdg);
		return buf;
	}
	const char *home = getenv("HOME");
	if (!home) return NULL;
	snprintf(buf, size, "%s/.local/share", home);
	return buf;
}

// Absolute path of the running executable, used as Exec= in the entry.
static void ExecPath(char *buf, size_t size)
{
	ssize_t n = readlink("/proc/self/exe", buf, size - 1);
	if (n > 0) buf[n] = '\0';
	else snprintf(buf, size, "SoniCPort");
}

void DesktopIcon_Sync(void)
{
	static bool done; // write once per process run; cheap repeat on change
	char data_home[512];
	if (!DataHome(data_home, sizeof(data_home))) return;

	int w = Render_AppIconWidth(), h = Render_AppIconHeight();
	const unsigned char *pixels = Render_AppIconPixels();

	// 1. Icon into the hicolor theme. A name per choice keeps icon caches
	//    from serving a stale image after the selection changes.
	const char *icon_name = Render_AppIconName();
	char icon_file[64];
	snprintf(icon_file, sizeof(icon_file), "SoniCPort-%s.png", icon_name);
	char icon_dir[600], icon_path[700];
	snprintf(icon_dir, sizeof(icon_dir), "%s/icons/hicolor/%dx%d/apps", data_home, w, h);
	if (!MkdirAll(icon_dir)) return;
	snprintf(icon_path, sizeof(icon_path), "%s/%s", icon_dir, icon_file);
	if (!WritePng(icon_path, w, h, pixels)) return;

	// 2. Desktop entry (create if missing; never overwrite a foreign one).
	char app_dir[600], desktop_path[700];
	snprintf(app_dir, sizeof(app_dir), "%s/applications", data_home);
	if (!MkdirAll(app_dir)) return;
	snprintf(desktop_path, sizeof(desktop_path), "%s/SoniCPort.desktop", app_dir);

	FILE *existing = fopen(desktop_path, "r");
	if (existing)
	{
		char line[256];
		bool ours = false;
		while (fgets(line, sizeof(line), existing))
			if (strstr(line, "Managed by SoniCPort")) { ours = true; break; }
		fclose(existing);
		if (!ours) return; // leave a user's own entry alone
	}

	char exec[512];
	ExecPath(exec, sizeof(exec));
	FILE *f = fopen(desktop_path, "w");
	if (!f) return;
	fprintf(f,
		"[Desktop Entry]\n"
		"# Managed by SoniCPort -- regenerated automatically, do not edit.\n"
		"Type=Application\n"
		"Name=SoniCPort\n"
		"Comment=Sonic the Hedgehog port\n"
		"Exec=%s\n"
		"Icon=SoniCPort-%s\n"
		"Terminal=false\n"
		"Categories=Game;\n", exec, icon_name);
	fclose(f);

	done = true;
	(void)done;
}

#else // Not desktop Linux.

void DesktopIcon_Sync(void) {}

#endif
