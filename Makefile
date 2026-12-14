BUILD := build
EXE := $(abspath $(BUILD))/clinica
GUI ?= ON

CMAKE_OPCOES := -DCLINICA_GUI=$(GUI)

ifeq ($(GUI),ON)
QT_PREFIXO := $(shell brew --prefix qt 2>/dev/null)
ifneq ($(QT_PREFIXO),)
CMAKE_OPCOES += -DCMAKE_PREFIX_PATH=$(QT_PREFIXO)
endif
endif

.PHONY: all roda verifica janela limpa

all:
	cmake -S . -B "$(BUILD)" $(CMAKE_OPCOES)
	cmake --build "$(BUILD)"

roda: all
	cmake "-DPROGRAMA=$(EXE)" -P cmake/Rodar.cmake

verifica: all
	cmake "-DPROGRAMA=$(EXE)" -DVERIFICAR=ON -P cmake/Rodar.cmake

janela: all
	"$(abspath $(BUILD))/clinica_gui"

limpa:
	cmake -E remove_directory "$(BUILD)"
