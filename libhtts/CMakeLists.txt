cmake_minimum_required(VERSION 3.18)   # 3.18: file(ARCHIVE_EXTRACT)
project(libhtts)

IF(MSVC)
	ADD_DEFINITIONS(/D _CRT_SECURE_NO_WARNINGS)
ENDIF(MSVC)

# -----------------------------------------------------------------------------
# ONNX Runtime: downloaded from the internet (Microsoft's official NuGet package)
# into the build folder. There is no copy in the source tree: deleting build/
# means it is downloaded again the next time you run cmake.
# -----------------------------------------------------------------------------
set(ONNXRUNTIME_VERSION "1.23.2" CACHE STRING "Exact ONNX Runtime version to download")
set(ONNXRUNTIME_SHA256 "" CACHE STRING "Expected SHA-256 of the package (it changes with the version)")
set(ONNXRUNTIME_URL "" CACHE STRING "Optional: a different download address (a mirror)")
if(NOT ONNXRUNTIME_URL)
    set(ONNXRUNTIME_URL "https://www.nuget.org/api/v2/package/Microsoft.ML.OnnxRuntime/${ONNXRUNTIME_VERSION}")
endif()

# Which library inside the package: PC (x86-64) or ARM64 board (Jetson, Raspberry Pi)
if(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64")
    set(ONNXRUNTIME_RID linux-arm64)
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64")
    set(ONNXRUNTIME_RID linux-x64)
else()
    message(FATAL_ERROR "No ONNX Runtime library for processor ${CMAKE_SYSTEM_PROCESSOR}")
endif()

set(ONNXRUNTIME_DEPS ${CMAKE_BINARY_DIR}/_deps)
set(ONNXRUNTIME_PKG ${ONNXRUNTIME_DEPS}/Microsoft.ML.OnnxRuntime.${ONNXRUNTIME_VERSION}.nupkg)

# Download (once per build folder: later cmake runs in the same build/ reuse it)
if(NOT EXISTS ${ONNXRUNTIME_PKG})
    message(STATUS "ONNX Runtime: downloading ${ONNXRUNTIME_URL}")
    file(DOWNLOAD ${ONNXRUNTIME_URL} ${ONNXRUNTIME_PKG}.part SHOW_PROGRESS STATUS DOWNLOAD_STATUS)
    list(GET DOWNLOAD_STATUS 0 DOWNLOAD_CODE)
    if(NOT DOWNLOAD_CODE EQUAL 0)
        list(GET DOWNLOAD_STATUS 1 DOWNLOAD_ERROR)
        file(REMOVE ${ONNXRUNTIME_PKG}.part)
        message(FATAL_ERROR "Could not download ONNX Runtime ${ONNXRUNTIME_VERSION}: ${DOWNLOAD_ERROR}\n"
            "Check the internet connection (and the proxy, if you use one) and run cmake again.")
    endif()
    file(RENAME ${ONNXRUNTIME_PKG}.part ${ONNXRUNTIME_PKG})
endif()

# Check it's exactly the expected file
file(SHA256 ${ONNXRUNTIME_PKG} ONNXRUNTIME_ACTUAL_SHA256)
if(ONNXRUNTIME_SHA256)
    if(NOT ONNXRUNTIME_ACTUAL_SHA256 STREQUAL ONNXRUNTIME_SHA256)
        file(REMOVE ${ONNXRUNTIME_PKG})   # so the next cmake run downloads it again
        message(FATAL_ERROR "The downloaded ONNX Runtime package has the wrong SHA-256:\n"
            "  expected ${ONNXRUNTIME_SHA256}\n  found    ${ONNXRUNTIME_ACTUAL_SHA256}")
    endif()
else()
    message(WARNING "ONNXRUNTIME_SHA256 is empty. The downloaded package's SHA-256 is\n  ${ONNXRUNTIME_ACTUAL_SHA256}\n"
        "Write it in ONNXRUNTIME_SHA256 to make sure every download is exactly this file.")
endif()

# Unpack (a .nupkg is a zip) and rebuild the usual layout, include/ and lib/,
# so onnxruntime_SOURCE_DIR works as before for the rest of the build.
set(onnxruntime_SOURCE_DIR ${ONNXRUNTIME_DEPS}/onnxruntime-${ONNXRUNTIME_VERSION}-${ONNXRUNTIME_RID})
if(NOT EXISTS ${onnxruntime_SOURCE_DIR}/.done)
    set(_pkg_dir ${ONNXRUNTIME_DEPS}/onnxruntime-${ONNXRUNTIME_VERSION}-nupkg)
    file(REMOVE_RECURSE ${_pkg_dir} ${onnxruntime_SOURCE_DIR})
    file(ARCHIVE_EXTRACT INPUT ${ONNXRUNTIME_PKG} DESTINATION ${_pkg_dir})
    set(_lib ${_pkg_dir}/runtimes/${ONNXRUNTIME_RID}/native/libonnxruntime.so)
    if(NOT EXISTS ${_lib})
        message(FATAL_ERROR "The package has no ${ONNXRUNTIME_RID}/native/libonnxruntime.so")
    endif()
    file(COPY ${_pkg_dir}/build/native/include DESTINATION ${onnxruntime_SOURCE_DIR})
    file(COPY ${_lib} DESTINATION ${onnxruntime_SOURCE_DIR}/lib)
    # The package has only libonnxruntime.so, but programs ask for libonnxruntime.so.1 (its soname)
    file(CREATE_LINK libonnxruntime.so ${onnxruntime_SOURCE_DIR}/lib/libonnxruntime.so.1 SYMBOLIC)
    file(REMOVE_RECURSE ${_pkg_dir})
    file(TOUCH ${onnxruntime_SOURCE_DIR}/.done)
endif()
message(STATUS "ONNX Runtime ${ONNXRUNTIME_VERSION} (${ONNXRUNTIME_RID}): ${onnxruntime_SOURCE_DIR}")

# Crear target IMPORTED
add_library(onnxruntime SHARED IMPORTED)
set_target_properties(onnxruntime PROPERTIES
    IMPORTED_LOCATION ${onnxruntime_SOURCE_DIR}/lib/libonnxruntime.so
    IMPORTED_SONAME libonnxruntime.so.1
    INTERFACE_INCLUDE_DIRECTORIES ${onnxruntime_SOURCE_DIR}/include
    INTERFACE_ONNXRUNTIME_SOURCE_DIR ${onnxruntime_SOURCE_DIR}
)

file(GLOB ONNX_LIBS "${onnxruntime_SOURCE_DIR}/lib/libonnxruntime.so*")
install(FILES ${ONNX_LIBS} DESTINATION lib)

add_subdirectory(src)