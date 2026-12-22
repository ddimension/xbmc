# Binary add-ons for hosts that cannot load libraries at run time: builds libkodi-static-addons.a,
# which Kodi links when configured with -DWASM_STATIC_ADDONS=<that archive and its dependencies>.
#
#   emcmake cmake -S tools/wasm/addons -B <build> -DPVR_HTS_DIR=... -DINPUTSTREAM_WHEP_DIR=... -DWHEP_DEPS_PREFIX=...
#
# All add-ons end up in one program, so everything an add-on shares by name with another one is
# renamed: the entry points and the C++ helper classes of the add-on kit (namespace kodi).
cmake_minimum_required(VERSION 3.20)
project(kodi-static-addons C CXX)

set(KODI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
set(PVR_HTS_DIR "" CACHE PATH "Sources of pvr.hts")
set(INPUTSTREAM_WHEP_DIR "" CACHE PATH "Sources of inputstream.whep")
set(WHEP_DEPS_PREFIX "" CACHE PATH "Headers and archives of libdatachannel and OpenSSL")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_EXTENSIONS ON)
add_compile_options(-pthread -fwasm-exceptions)
include_directories(${KODI_DIR}/xbmc/addons/kodi-dev-kit/include ${WHEP_DEPS_PREFIX}/include)

set(ADDON_DECLARATIONS "")
set(ADDON_ENTRIES "")

# add_static_addon(<id> <sources>...)
function(add_static_addon id)
  string(MAKE_C_IDENTIFIER ${id} cid)
  add_library(${cid} OBJECT ${ARGN})
  target_compile_definitions(${cid} PRIVATE
    kodi=kodi_${cid}
    ADDON_Create=${cid}_ADDON_Create
    ADDON_GetTypeVersion=${cid}_ADDON_GetTypeVersion
    ADDON_GetTypeMinVersion=${cid}_ADDON_GetTypeMinVersion)
  target_sources(kodi-static-addons PRIVATE $<TARGET_OBJECTS:${cid}>)
  set(ADDON_DECLARATIONS "${ADDON_DECLARATIONS}int ${cid}_ADDON_Create(void*);\nconst char* ${cid}_ADDON_GetTypeVersion(int);\nconst char* ${cid}_ADDON_GetTypeMinVersion(int);\n" PARENT_SCOPE)
  set(ADDON_ENTRIES "${ADDON_ENTRIES}    {\"${id}.so\", &${cid}_ADDON_Create, &${cid}_ADDON_GetTypeVersion, &${cid}_ADDON_GetTypeMinVersion},\n" PARENT_SCOPE)
endfunction()

add_library(kodi-static-addons STATIC ${CMAKE_CURRENT_BINARY_DIR}/registry.cpp network.c)
target_include_directories(kodi-static-addons PRIVATE ${KODI_DIR}/xbmc)

if(INPUTSTREAM_WHEP_DIR)
  file(GLOB _src ${INPUTSTREAM_WHEP_DIR}/src/*.cpp)
  add_static_addon(inputstream.whep ${_src})
  target_include_directories(inputstream_whep PRIVATE ${INPUTSTREAM_WHEP_DIR}/src ${INPUTSTREAM_WHEP_DIR}/lib/whep-client)
  # both add-ons use this library, it knows nothing about Kodi
  target_sources(kodi-static-addons PRIVATE ${INPUTSTREAM_WHEP_DIR}/lib/whep-client/WHEPTransport.cpp)
endif()

if(PVR_HTS_DIR)
  file(GLOB_RECURSE _src ${PVR_HTS_DIR}/src/*.cpp)
  add_static_addon(pvr.hts ${_src})
  target_include_directories(pvr_hts PRIVATE ${PVR_HTS_DIR}/src ${PVR_HTS_DIR}/lib ${INPUTSTREAM_WHEP_DIR}/lib/whep-client)
  foreach(_f htsbuf htsmsg_binary htsmsg htsstr sha1)
    target_sources(kodi-static-addons PRIVATE ${PVR_HTS_DIR}/lib/libhts/${_f}.c)
  endforeach()
endif()

configure_file(registry.cpp.in registry.cpp @ONLY)
