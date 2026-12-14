cmake_minimum_required(VERSION 3.16)
project(clinica VERSION 3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CLINICA_GUI "Constroi o front-end grafico em Qt (clinica_gui)" ON)

set(PORTAO_DE_AVISOS
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror
)

add_library(clinica_classes STATIC
    src/atendimento.cpp
    src/consulta.cpp
    src/exame.cpp
    src/procedimento.cpp
    src/prontuario.cpp
    src/erros.cpp
    src/recusa.cpp
    src/servicos.cpp
)
target_include_directories(clinica_classes PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_options(clinica_classes PRIVATE ${PORTAO_DE_AVISOS})

add_executable(clinica src/main.cpp)
target_link_libraries(clinica PRIVATE clinica_classes)
target_compile_options(clinica PRIVATE ${PORTAO_DE_AVISOS})

if(CLINICA_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)

    add_executable(clinica_gui
        gui/main.cpp
        gui/janela_prontuario.cpp
        gui/janela_prontuario.hpp
    )
    target_link_libraries(clinica_gui PRIVATE clinica_classes Qt6::Widgets)
    target_compile_options(clinica_gui PRIVATE ${PORTAO_DE_AVISOS})
endif()
