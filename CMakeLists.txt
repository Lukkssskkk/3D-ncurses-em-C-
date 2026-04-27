cmake_minimum_required(VERSION 3.10)

project(3d-cpp VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Dependencias do codigo
find_package(Curses REQUIRED)

add_library(3dlib INTERFACE)

target_include_directories(3dlib INTERFACE
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/lib>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(3dlib INTERFACE ${CURSES_LIBRARIES})

#Criação de executavel comum
file(GLOB SRC_FILES "src/*.cpp")

add_executable(3d-cpp ${SRC_FILES})
target_link_libraries(3d-cpp PRIVATE 3dlib)
target_include_directories(3d-cpp PRIVATE ${CURSES_INCLUDE_DIRS})

#Alvos de instalação
install(TARGETS 3d-cpp
    RUNTIME DESTINATION bin
)

install(DIRECTORY lib/
    DESTINATION include/3d-cpp
    FILES_MATCHING PATTERN "*.hpp"
)

#Tipos de compilação diferenciadas

add_custom_target(clear
    COMMAND ${CMAKE_COMMAND} --build . --target clean
)

add_custom_target(install_lib
    COMMAND ${CMAKE_COMMAND} --install . --prefix /usr/local
)

add_custom_target(install_all
    COMMAND ${CMAKE_COMMAND} --install .
)

#Ajuda sobre flags de compilação
add_custom_target(progect-help
    COMMAND ${CMAKE_COMMAND} -E echo "TARGET: progect-help, funciona como ajuda na compilação"
    COMMAND ${CMAKE_COMMAND} -E echo "make                  Compila o projeto"
    COMMAND ${CMAKE_COMMAND} -E echo "make clean            Limpa build"
    COMMAND ${CMAKE_COMMAND} -E echo "make clear            Alias para clean"
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMAND ${CMAKE_COMMAND} -E echo "make install          instala todas os arquivos, lib e 3d-cpp"
    COMMAND ${CMAKE_COMMAND} -E echo "make install_lib      instala a biblioteca"
    COMMAND ${CMAKE_COMMAND} -E echo "Executável:"
    COMMAND ${CMAKE_COMMAND} -E echo "  ./3d-cpp"
)