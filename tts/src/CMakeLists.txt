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
set(EXTLANGS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../libhtts/extlangs)  # adjust this path
set(EXTLANG_LIBS
    ${EXTLANGS_DIR}/extlangling_ca/lib/libahotts_espeak_monolithic.a
    ${EXTLANGS_DIR}/extlangling_gl/lib/libahotts_cotovia_monolithic.a
)

target_link_libraries(tts        PRIVATE htts ${EXTLANG_LIBS} onnxruntime)
target_link_libraries(tts_client PRIVATE htts ${EXTLANG_LIBS} onnxruntime)
target_link_libraries(tts_server PRIVATE htts ${EXTLANG_LIBS} onnxruntime)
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