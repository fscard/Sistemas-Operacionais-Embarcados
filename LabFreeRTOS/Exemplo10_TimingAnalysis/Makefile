# ==========================================================
# FreeRTOS - Exemplo 10
# Análise Temporal de Tarefas
# Response Time, Jitter, BCET e WCET
# ==========================================================

# Caminho para o kernel FreeRTOS
FREERTOS_DIR = ../../../FreeRTOS/FreeRTOS

# Nome do executável
TARGET = build/meu_exemplo10_timing_analysis

# ==========================================================
# Seleção do mecanismo de ativação
#
# USE_DELAY_UNTIL = 1 : vTaskDelayUntil()
# USE_DELAY_UNTIL = 0 : vTaskDelay()
#
# Por padrão, utiliza vTaskDelayUntil().
# ==========================================================

USE_DELAY_UNTIL ?= 1

# Compilador e flags
CC = gcc

CFLAGS = -Wall -O2 -ggdb3 -DprojCOVERAGE_TEST=0 -DprojENABLE_TRACING=0

CFLAGS += -DUSE_DELAY_UNTIL=$(USE_DELAY_UNTIL)

# Bibliotecas utilizadas
LDFLAGS = -lpthread

# Diretórios de include
INCLUDES = \
    -I. \
    -I$(FREERTOS_DIR)/Source/include \
    -I$(FREERTOS_DIR)/Source/portable/ThirdParty/GCC/Posix \
    -I$(FREERTOS_DIR)/Source/portable/ThirdParty/GCC/Posix/utils

# Fontes do FreeRTOS
SRC = \
    main.c \
    $(FREERTOS_DIR)/Source/list.c \
    $(FREERTOS_DIR)/Source/queue.c \
    $(FREERTOS_DIR)/Source/tasks.c \
    $(FREERTOS_DIR)/Source/timers.c \
    $(FREERTOS_DIR)/Source/event_groups.c \
    $(FREERTOS_DIR)/Source/portable/ThirdParty/GCC/Posix/port.c \
    $(FREERTOS_DIR)/Source/portable/ThirdParty/GCC/Posix/utils/wait_for_event.c \
    $(FREERTOS_DIR)/Source/portable/MemMang/heap_3.c

# Declaração dos alvos
.PHONY: all clean run periodic relative

# Compilação
all:
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) $(INCLUDES) $(LDFLAGS) -o $(TARGET)

# Compila e executa
run: all
	./$(TARGET)

# Executa utilizando vTaskDelayUntil()
periodic:
	$(MAKE) run USE_DELAY_UNTIL=1

# Executa utilizando vTaskDelay()
relative:
	$(MAKE) run USE_DELAY_UNTIL=0

# Remove os arquivos gerados
clean:
	rm -rf build