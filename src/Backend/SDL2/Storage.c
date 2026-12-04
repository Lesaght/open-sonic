#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif
#include "Storage.h"
#include "SDL.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <errno.h>
#include <unistd.h>
#endif

static char *PreferencePath(const char *name)
{
#ifdef _WIN32
	const wchar_t *root = _wgetenv(L"APPDATA");
	if (!root) return NULL;
	wchar_t directory[MAX_PATH], legacy[MAX_PATH];
	if (swprintf(directory, SDL_arraysize(directory), L"%ls\\SoniCPort", root) < 0 ||
	    (!CreateDirectoryW(directory, NULL) && GetLastError() != ERROR_ALREADY_EXISTS) ||
	    swprintf(directory, SDL_arraysize(directory), L"%ls\\SoniCPort\\Sonic", root) < 0)
		return NULL;
	/* Older MinGW builds compiled the missing path separators out of the
	   directory name. Move that directory intact before the first write. */
	if (GetFileAttributesW(directory) == INVALID_FILE_ATTRIBUTES &&
	    swprintf(legacy, SDL_arraysize(legacy), L"%lsSoniCPortSonic", root) >= 0 &&
	    (GetFileAttributesW(legacy) != INVALID_FILE_ATTRIBUTES)) {
		if (!MoveFileW(legacy, directory) && GetFileAttributesW(directory) == INVALID_FILE_ATTRIBUTES)
			return NULL;
	}
	if (!CreateDirectoryW(directory, NULL) && GetLastError() != ERROR_ALREADY_EXISTS) return NULL;
	size_t directory_length = wcslen(directory);
	size_t name_length = SDL_strlen(name);
	size_t wide_size = directory_length + name_length + 2;
	wchar_t *wide_path = SDL_malloc(wide_size * sizeof(wchar_t));
	if (!wide_path) return NULL;
	memcpy(wide_path, directory, directory_length * sizeof(wchar_t));
	wide_path[directory_length++] = L'\\';
	for (size_t i = 0; i < name_length; i++)
		wide_path[directory_length + i] = (unsigned char)name[i];
	wide_path[directory_length + name_length] = L'\0';
	char *path = SDL_iconv_string("UTF-8", "UTF-16LE", (const char *)wide_path,
		(SDL_wcslen(wide_path) + 1) * sizeof(wchar_t));
	SDL_free(wide_path);
	return path;
#else
	char *dir = SDL_GetPrefPath("SoniCPort", "Sonic");
	if (!dir) return NULL;
	size_t size = SDL_strlen(dir) + SDL_strlen(name) + 1;
	char *path = SDL_malloc(size);
	if (path) SDL_snprintf(path, size, "%s%s", dir, name);
	SDL_free(dir);
	return path;
#endif
}

bool Storage_Read(const char *name, void *data, size_t length)
{
	char *path = PreferencePath(name);
	SDL_RWops *file = path ? SDL_RWFromFile(path, "rb") : NULL;
	SDL_free(path);
	if (!file) return false;
	bool ok = SDL_RWsize(file) == (Sint64)length && SDL_RWread(file, data, length, 1) == 1;
	SDL_RWclose(file);
	return ok;
}

bool Storage_Delete(const char *name)
{
	char *path = PreferencePath(name);
	if (!path) return false;
#ifdef _WIN32
	wchar_t *wide_path = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", path, SDL_strlen(path) + 1);
	bool deleted = wide_path && (DeleteFileW(wide_path) != FALSE || GetLastError() == ERROR_FILE_NOT_FOUND);
	SDL_free(wide_path);
#else
	bool deleted = unlink(path) == 0 || errno == ENOENT;
#endif
	SDL_free(path);
	return deleted;
}

static bool WriteAndClose(FILE *file, const void *data, size_t size)
{
	bool ok = fwrite(data, 1, size, file) == size;
	return fclose(file) == 0 && ok;
}

// Finish a new file in the same directory before replacing the previous save.
bool Storage_Write(const char *name, const void *data, size_t size)
{
	char *path = PreferencePath(name);
	if (!path) return false;
	bool ok = false;
#ifdef _WIN32
	wchar_t *dest = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", path, SDL_strlen(path)+1);
	wchar_t *dir = dest ? _wcsdup(dest) : NULL;
	wchar_t *slash = dir ? wcsrchr(dir, L'\\') : NULL;
	wchar_t temp[MAX_PATH];
	if (slash) {
		slash[1] = 0;
		if (GetTempFileNameW(dir, L"scp", 0, temp)) {
			FILE *file = _wfopen(temp, L"wb");
			ok = file && WriteAndClose(file, data, size) &&
			     MoveFileExW(temp, dest, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
			if (!ok) DeleteFileW(temp);
		}
	}
	free(dir);
	SDL_free(dest);
#else
	size_t length = SDL_strlen(path) + sizeof(".XXXXXX");
	char *temp = SDL_malloc(length);
	if (temp) {
		SDL_snprintf(temp, length, "%s.XXXXXX", path);
		int fd = mkstemp(temp);
		if (fd >= 0) {
			FILE *file = fdopen(fd, "wb");
			if (!file) close(fd);
			ok = file && WriteAndClose(file, data, size) && rename(temp, path) == 0;
			if (!ok) unlink(temp);
		}
		SDL_free(temp);
	}
#endif
	if (!ok) SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Could not write %s", name);
	SDL_free(path);
	return ok;
}
