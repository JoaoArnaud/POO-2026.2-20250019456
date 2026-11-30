BUILD := build

.PHONY: all roda limpa

all:
	cmake -S . -B $(BUILD)
	cmake --build $(BUILD)

roda: all
	./$(BUILD)/clinica

limpa:
	cmake -E remove_directory $(BUILD)
