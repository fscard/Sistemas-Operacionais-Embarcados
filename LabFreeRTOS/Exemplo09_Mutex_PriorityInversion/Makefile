# ==========================================================
# FreeRTOS - Exemplo 09
# Mutex, Inversão de Prioridade e Herança de Prioridade
# ==========================================================

# Caminho para o kernel FreeRTOS
FREERTOS_DIR = ../../../FreeRTOS/FreeRTOS

# Nome do executável
TARGET = build/meu_exemplo9_priority_inversion

# ==========================================================
# Seleção do mecanismo de sincronização
#
# USE_MUTEX = 0 : Semáforo binário (sem herança de prioridade)
# USE_MUTEX = 1 : Mutex (com herança de prioridade)
#
# Por padrão, utiliza o semáforo binário.
# ==========================================================

USE_MUTEX ?= 0

# Compilador e flags
CC = gcc

CFLAGS = -Wall -O2 -ggdb3 -DprojCOVERAGE_TEST=0 -DprojENABLE_TRACING=0

# Passa a configuração USE_MUTEX para o código-fonte
CFLAGS += -DUSE_MUTEX=$(USE_MUTEX)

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

# Declaração dos alvos que não representam arquivos
.PHONY: all clean run binary mutex

# Regra principal de compilação
all:
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) $(INCLUDES) $(LDFLAGS) -o $(TARGET)

# Compila e executa o programa
run: all
	./$(TARGET)

# Compila e executa utilizando semáforo binário
binary:
	$(MAKE) run USE_MUTEX=0

# Compila e executa utilizando mutex
mutex:
	$(MAKE) run USE_MUTEX=1

# Remove os arquivos gerados durante a compilação
clean:
	rm -rf build
