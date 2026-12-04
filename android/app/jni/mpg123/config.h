#ifndef MPG123_ANDROID_CONFIG_H
#define MPG123_ANDROID_CONFIG_H

#define HAVE_STDLIB_H 1
#define HAVE_STDINT_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UNISTD_H 1
#define HAVE_STRERROR 1
#define HAVE_STDLIB_H 1
#define HAVE_LIMITS_H 1
#define HAVE_SIGNAL_H 1
#define HAVE_DIRENT_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_STRINGS_H 1
#define HAVE_INTTYPES_H 1
#define STDC_HEADERS 1
#define HAVE_MMAP 1
#define HAVE_DLFCN_H 1
#define HAVE_SYS_STAT_H 1
#define NO_ICY 1
#define NO_ID3V2 1
#define NO_DOWNSAMPLE 1
#define NO_32BIT 1
#define NO_8BIT 1
#define NO_REAL 1
#define NO_STRING 1
#define NO_WARNING 1
#define NO_ERRORMSG 1
#define NO_EQUALIZER 1
#define ACCURATE_ROUNDING 1
#define HAVE_STRTOK_R 1
#define HAVE_STRDUP 1

#define LFS_LARGEFILE_64 1
#define HAVE_OFF_T 1
#define HAVE_SIZE_T 1
#if defined(__LP64__) || defined(__USE_FILE_OFFSET64)
#define SIZEOF_OFF_T 8
#else
#define SIZEOF_OFF_T 4
#endif
#define SIZEOF_SIZE_T __SIZEOF_SIZE_T__
#define SIZEOF_LONG __SIZEOF_LONG__
#define SIZEOF_INT 4

#define DEFAULT_OUTPUT_MODULE "dummy"
#define PKGLIBDIR ""
#define LT_MODULE_EXT ".so"

#endif
