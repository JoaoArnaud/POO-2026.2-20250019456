cmake_minimum_required(VERSION 3.16)

if(NOT DEFINED PROGRAMA OR NOT EXISTS "${PROGRAMA}")
    message(FATAL_ERROR "Informe o caminho do executavel em PROGRAMA")
endif()

execute_process(
    COMMAND "${PROGRAMA}"
    RESULT_VARIABLE resultado
    OUTPUT_VARIABLE saida
)

execute_process(COMMAND "${CMAKE_COMMAND}" -E echo_append "${saida}")

if(NOT resultado STREQUAL "0")
    message(FATAL_ERROR "A demonstracao falhou: ${resultado}")
endif()

if(VERIFICAR)
    string(REPLACE "\r\n" "\n" saida "${saida}")
    if(NOT saida MATCHES "(^|\n)vivos=0\n?$")
        message(FATAL_ERROR "A ultima linha da demonstracao deve ser vivos=0")
    endif()
endif()
