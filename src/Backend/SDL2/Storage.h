#pragma once

#include <stdbool.h>
#include <stddef.h>

bool Storage_Read(const char *name, void *data, size_t length);
bool Storage_Write(const char *name, const void *data, size_t length);
bool Storage_Delete(const char *name);
