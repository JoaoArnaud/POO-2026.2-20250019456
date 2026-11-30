BUILD := build
EXE := $(abspath $(BUILD))/clinica

.PHONY: all roda verifica limpa

all:
	cmake -S . -B "$(BUILD)"
	cmake --build "$(BUILD)"

roda: all
	cmake "-DPROGRAMA=$(EXE)" -P cmake/Rodar.cmake

verifica: all
	cmake "-DPROGRAMA=$(EXE)" -DVERIFICAR=ON -P cmake/Rodar.cmake

limpa:
	cmake -E remove_directory "$(BUILD)"
