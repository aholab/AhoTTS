project(tts_multilingual)
include_directories (../../libhtts/include)
include_directories (.)
IF(MSVC)
    ADD_DEFINITIONS(/D _CRT_SECURE_NO_WARNINGS)
ENDIF(MSVC)
link_directories(../../../lib)
add_executable(tts main.cpp) 
add_executable(tts_client Socket.cpp Socket_Cliente.cpp Cliente.cpp)
add_executable(tts_server Socket.cpp Socket_Servidor.cpp Servidor.cpp)
#SET_TARGET_PROPERTIES(tts PROPERTIES LINKER_LANGUAGE CXX)
target_link_libraries(tts PRIVATE htts onnxruntime)
target_link_libraries(tts_client PRIVATE htts onnxruntime)
target_link_libraries(tts_server PRIVATE htts onnxruntime)

set_target_properties(tts tts_client tts_server PROPERTIES
    INSTALL_RPATH "$ORIGIN"
)
set_target_properties(tts PROPERTIES
    BUILD_RPATH "$ORIGIN"
)

install(TARGETS tts tts_client tts_server
    RUNTIME DESTINATION bin
)
# Copiar libonnxruntime.so desde la instalación de libhtts
# set(LIB_INSTALL_DIR "${CMAKE_INSTALL_PREFIX}/lib")
# install(FILES "${LIB_INSTALL_DIR}/libonnxruntime.so"
#     DESTINATION bin
# )


# Copy ONNX Runtime from libhtts's install: the real library file
# and its version links (.so, .so.1, ...), not just the libonnxruntime.so link
file(GLOB ONNX_LIBS "${CMAKE_INSTALL_PREFIX}/lib/libonnxruntime.so*")
install(FILES ${ONNX_LIBS} DESTINATION bin)