# WebAssembly (Emscripten) architecture setup
include(cmake/scripts/wasm/Linkers.txt)

set(TV_MEMORY_MB 384 CACHE STRING "Linear memory of the TV build in MB")

set(CORE_MAIN_SOURCE ${CMAKE_SOURCE_DIR}/xbmc/platform/wasm/main.cpp)

list(APPEND ARCH_DEFINES -DTARGET_POSIX -DTARGET_WASM)
set(PLATFORM_DIR platform/wasm)
set(PLATFORMDEFS_DIR platform/posix)

set(CMAKE_SYSTEM_NAME Emscripten)

if(WITH_ARCH)
  set(ARCH ${WITH_ARCH})
else()
  set(ARCH wasm32-unknown-emscripten)
endif()

if(WITH_CPU)
  set(CPU ${WITH_CPU})
else()
  set(CPU wasm32)
endif()

set(NEON False)

# Cannot run unit tests on host
set(HOST_CAN_EXECUTE_TARGET FALSE)

# Prefer internal libs when cross-compiling to wasm (typical for depends builds)
set(USE_INTERNAL_LIBS ON)

set(APP_BINARY_SUFFIX ".js")

# emcc --profiling keeps function names in the build so browser DevTools can
# attribute samples; it is off by default because it inflates the binary.
option(ENABLE_WASM_PROFILING "Enable Emscripten --profiling (CPU profiling in browser DevTools)" OFF)

# The module runs inside a native host (tools/wasm/tv) instead of a browser. The host implements
# every import, so symbols without a WebAssembly definition (GLES, tv.*) are left unresolved.
add_compile_options(-pthread -fwasm-exceptions)
add_link_options(-pthread -fwasm-exceptions)
add_link_options(
  "SHELL:-sPTHREAD_POOL_SIZE=0"
  "SHELL:-sINITIAL_MEMORY=${TV_MEMORY_MB}MB"
  "SHELL:-sALLOW_MEMORY_GROWTH=0"
  "SHELL:-sSTACK_SIZE=2MB"
  "SHELL:-sDEFAULT_PTHREAD_STACK_SIZE=512KB"
  "SHELL:-sERROR_ON_UNDEFINED_SYMBOLS=0"
  "SHELL:-sASSERTIONS=0"
  "SHELL:-sEXIT_RUNTIME=1"
  "SHELL:--profiling-funcs"
  # Merging every function with a single caller creates functions of 90000 lines, which the compiler
  # that turns the translated module into TV code cannot handle.
  "SHELL:-sBINARYEN_EXTRA_PASSES=--one-caller-inline-max-function-size=300"
)

# libmicrohttpd's TLS support needs the first four; its package does not list them for static linking.
# pysqlite is Python's _sqlite3 module, see XBPython.cpp.
foreach(_lib pysqlite gnutls hogweed nettle gmp)
  add_link_options(${DEPENDS_PATH}/lib/lib${_lib}.a)
endforeach()

# Binary add-ons cannot be loaded at run time, but they can be linked in, see tools/wasm/addons.
set(WASM_STATIC_ADDONS "" CACHE STRING "Archives with binary add-ons to link into Kodi")
if(WASM_STATIC_ADDONS)
  list(APPEND ARCH_DEFINES -DHAS_STATIC_ADDONS)
  add_link_options(${WASM_STATIC_ADDONS})
endif()

set(ENABLE_UPNP OFF CACHE BOOL "UPnP not available in browser" FORCE)
set(ENABLE_TESTING OFF CACHE BOOL "Tests do not run in browser" FORCE)
set(ADDONS_CONFIGURE_AT_STARTUP OFF CACHE BOOL "Binary addons not dynamically loaded in WASM" FORCE)
set(ENABLE_OPTICAL OFF CACHE BOOL "No optical drives in browser" FORCE)
set(ENABLE_DVDCSS OFF CACHE BOOL "libdvdcss disabled for WASM" FORCE)
set(ENABLE_AIRTUNES OFF CACHE BOOL "AirTunes not available in browser" FORCE)
set(ENABLE_EVENTCLIENTS OFF CACHE BOOL "Event clients not used for WASM" FORCE)
set(ENABLE_INTERNAL_FFMPEG ON CACHE BOOL "No system FFmpeg for Emscripten" FORCE)

