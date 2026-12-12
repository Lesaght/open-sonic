cmake_minimum_required(VERSION 3.6)
project(mpg123 C ASM)

# Generic C decoder, shared by every Android ABI. Sound.c uses the feed
# reader and converts all soundtrack rates to the SDL mix rate.
file(GLOB MPG123_C2 ${CMAKE_CURRENT_LIST_DIR}/libmpg123/*.c)
set(MPG123_C "")
foreach(f ${MPG123_C2})
  get_filename_component(n ${f} NAME)
  if(n MATCHES "^(dct64_altivec|dct64_avx|dct64_avx_float|dct64_i386|dct64_i486|dct64_neon|dct64_neon64|dct64_sse|dct64_x86_64|dct64_x86_64_float)\\.c$")
    continue()
  endif()
  if(n MATCHES "^synth_.*\\.(c|S)$")
    continue()
  endif()
  if(n MATCHES "^getcpuflags.*\\.(c|S)$")
    continue()
  endif()
  if(n MATCHES "^(check_neon|tabinit_mmx)\\.S$")
    continue()
  endif()
  if(n MATCHES "^(calctables|testcpu|feature|system)\\.c$")
    continue()
  endif()
  list(APPEND MPG123_C ${f})
endforeach()

add_library(mpg123 STATIC
  ${MPG123_C}
  ${CMAKE_CURRENT_LIST_DIR}/compat/compat.c
  ${CMAKE_CURRENT_LIST_DIR}/compat/compat_str.c
)
target_include_directories(mpg123 PUBLIC
  ${CMAKE_CURRENT_LIST_DIR}/include
  ${CMAKE_CURRENT_LIST_DIR}
  ${CMAKE_CURRENT_LIST_DIR}/libmpg123
  ${CMAKE_CURRENT_LIST_DIR}/common
  ${CMAKE_CURRENT_LIST_DIR}/compat
)
target_compile_definitions(mpg123 PRIVATE HAVE_CONFIG_H OPT_GENERIC REAL_IS_FLOAT NO_FEATURE_REPORT)
