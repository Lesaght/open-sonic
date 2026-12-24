# Keep the original MP3 and WAV bytes in a read-only section. SDL streams them
# directly from memory, so a standalone build never needs to unpack files.
get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/../audio_source" ABSOLUTE)
file(GLOB tracks RELATIVE "${root}" "${root}/*.mp3")
file(GLOB effects RELATIVE "${root}" "${root}/sfx/*.wav")
if(NOT tracks OR NOT effects)
    message(FATAL_ERROR "Missing music or effects in ${root}")
endif()
file(WRITE "${OUTPUT}" [=[
extern const unsigned char audio_bytes[];
__asm__(
#if defined(__APPLE__)
    ".section __TEXT,__const\n.globl _audio_bytes\n_audio_bytes:\n"
#elif defined(_WIN32)
    ".section .rdata,\"dr\"\n.globl audio_bytes\naudio_bytes:\n"
#else
    ".section .rodata\n.globl audio_bytes\naudio_bytes:\n"
#endif
]=])
set(offset 0)
set(index "")
foreach(name IN LISTS tracks effects)
    file(SIZE "${root}/${name}" size)
    file(APPEND "${OUTPUT}" "    \".incbin \\\"${root}/${name}\\\"\\n\"\n")
    string(APPEND index "    {\"${name}\", ${offset}, ${size}},\n")
    math(EXPR offset "${offset} + ${size}")
endforeach()
file(APPEND "${OUTPUT}" "    \".text\\n\");\nstatic const struct { const char *name; size_t offset; int size; } audio_files[] = {\n${index}};\n")
