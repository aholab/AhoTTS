cmake_minimum_required(VERSION 3.14) 
project(libhtts)


IF(MSVC)
	ADD_DEFINITIONS(/D _CRT_SECURE_NO_WARNINGS)
ENDIF(MSVC)

include(FetchContent)

set(ONNXRUNTIME_VERSION 1.17.0)
set(ONNXRUNTIME_URL
    https://github.com/microsoft/onnxruntime/releases/download/v${ONNXRUNTIME_VERSION}/onnxruntime-linux-x64-${ONNXRUNTIME_VERSION}.tgz
)

FetchContent_Declare(
    onnxruntime
    URL ${ONNXRUNTIME_URL}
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