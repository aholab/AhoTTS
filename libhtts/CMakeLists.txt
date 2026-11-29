cmake_minimum_required(VERSION 3.14) 
project(libhtts)


IF(MSVC)
	ADD_DEFINITIONS(/D _CRT_SECURE_NO_WARNINGS)
ENDIF(MSVC)

include(FetchContent)

set(ONNXRUNTIME_VERSION 1.23.2)
set(ONNXRUNTIME_ARCHIVE onnxruntime.tgz)
set(ONNXRUNTIME_URL
    https://github.com/microsoft/onnxruntime/releases/download/v${ONNXRUNTIME_VERSION}/${ONNXRUNTIME_ARCHIVE}
)
# Local copy, kept outside build/ so it survives "rm -rf build"
set(ONNXRUNTIME_LOCAL ${CMAKE_CURRENT_SOURCE_DIR}/${ONNXRUNTIME_ARCHIVE})

# Download only if the archive isn't there yet
if(EXISTS ${ONNXRUNTIME_LOCAL})
    message(STATUS "ONNX Runtime: using local ${ONNXRUNTIME_LOCAL}")
else()
    message(STATUS "ONNX Runtime: downloading ${ONNXRUNTIME_URL}")
    file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/extern)
    file(DOWNLOAD ${ONNXRUNTIME_URL} ${ONNXRUNTIME_LOCAL}.part
         SHOW_PROGRESS STATUS DOWNLOAD_STATUS)
    list(GET DOWNLOAD_STATUS 0 DOWNLOAD_CODE)
    if(NOT DOWNLOAD_CODE EQUAL 0)
        list(GET DOWNLOAD_STATUS 1 DOWNLOAD_ERROR)
        file(REMOVE ${ONNXRUNTIME_LOCAL}.part)
        message(FATAL_ERROR
            "Could not download ONNX Runtime: ${DOWNLOAD_ERROR}\n"
            "Copy ${ONNXRUNTIME_ARCHIVE} into ${CMAKE_CURRENT_SOURCE_DIR}/extern/ and run cmake again.")
    endif()
    file(RENAME ${ONNXRUNTIME_LOCAL}.part ${ONNXRUNTIME_LOCAL})
endif()
FetchContent_Declare(
    onnxruntime
    URL ${ONNXRUNTIME_LOCAL}
)

FetchContent_MakeAvailable(onnxruntime)

# Crear target IMPORTED
add_library(onnxruntime SHARED IMPORTED)

set_target_properties(onnxruntime PROPERTIES
    IMPORTED_LOCATION
        ${onnxruntime_SOURCE_DIR}/lib/libonnxruntime.so
    INTERFACE_INCLUDE_DIRECTORIES
        ${onnxruntime_SOURCE_DIR}/include
	INTERFACE_ONNXRUNTIME_SOURCE_DIR ${onnxruntime_SOURCE_DIR}  
)

file(GLOB ONNX_LIBS
    "${onnxruntime_SOURCE_DIR}/lib/libonnxruntime.so*"
)

install(FILES ${ONNX_LIBS} DESTINATION lib)

add_subdirectory(src)