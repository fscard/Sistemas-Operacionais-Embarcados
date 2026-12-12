//*
 * =====================================================================
 * FREERTOS - EXEMPLO 09
 * MUTEX, INVERSÃO DE PRIORIDADE E HERANÇA DE PRIORIDADE
 * =====================================================================
 *
 * DESCRIÇÃO:
 *
 * Este exemplo demonstra o problema da inversão de prioridade
 * (Priority Inversion) em sistemas operacionais de tempo real e
 * como o FreeRTOS utiliza o mecanismo de herança de prioridade
 * (Priority Inheritance) para minimizar esse problema.
 *
 * O mesmo programa permite realizar dois experimentos:
 *
 *   Experimento 1: Semáforo binário (sem herança de prioridade).
 *   Experimento 2: Mutex (com herança de prioridade).
 *
 * A seleção do mecanismo de sincronização é realizada durante
 * a compilação, por meio da variável USE_MUTEX do Makefile.
 *
 * =====================================================================
 * OBJETIVOS DIDÁTICOS
 * =====================================================================
 *
 * 1. Compreender o problema da inversão de prioridade.
 * 2. Compreender o mecanismo de herança de prioridade.
 * 3. Diferenciar semáforos binários e mutexes.
 * 4. Observar o comportamento do escalonador preemptivo.
 * 5. Verificar a alteração dinâmica da prioridade de uma tarefa.
 * 6. Medir o tempo de bloqueio de uma tarefa de alta prioridade.
 * 7. Avaliar o impacto da inversão de prioridade em sistemas
 *    operacionais de tempo real.
 *
 * =====================================================================
 * ORGANIZAÇÃO DAS TAREFAS
 * =====================================================================
 *
 * O programa utiliza três tarefas concorrentes:
 *
 * +------------+------------+------------+----------------+
 * | Tarefa     | Prioridade | Ativação   | Tempo de CPU   |
 * +------------+------------+------------+----------------+
 * | TaskHigh   |     3      | 100 ms     |  100 ms        |
 * | TaskMedium |     2      | 200 ms     | 2000 ms        |
 * | TaskLow    |     1      | Imediata   | 1000 ms        |
 * +------------+------------+------------+----------------+
 *
 * TaskLow:
 *   - Obtém inicialmente o recurso compartilhado.
 *   - Realiza processamento durante 1000 ms de CPU.
 *   - Verifica sua prioridade durante a execução.
 *   - Libera o recurso compartilhado.
 *
 * TaskMedium:
 *   - Não utiliza o recurso compartilhado.
 *   - Realiza processamento intensivo durante 2000 ms de CPU.
 *   - Disputa o processador com a TaskLow.
 *   - Pode prolongar o bloqueio da TaskHigh quando não existe
 *     herança de prioridade.
 *
 * TaskHigh:
 *   - Solicita o recurso compartilhado após 100 ms.
 *   - Fica bloqueada enquanto o recurso estiver ocupado.
 *   - Mede o tempo de espera para obter o recurso.
 *   - Realiza processamento durante 100 ms de CPU.
 *   - Libera o recurso compartilhado.
 *
 * =====================================================================
 * EXPERIMENTO 1 - SEMÁFORO BINÁRIO
 * =====================================================================
 *
 * Neste experimento, o recurso compartilhado é protegido por um
 * semáforo binário criado com xSemaphoreCreateBinary().
 *
 * O semáforo binário não implementa herança de prioridade.
 *
 * Sequência esperada:
 *
 *   1. TaskLow obtém o semáforo.
 *   2. TaskHigh tenta obter o semáforo e fica bloqueada.
 *   3. TaskMedium interrompe a execução da TaskLow.
 *   4. TaskHigh permanece bloqueada durante a execução da TaskMedium.
 *   5. TaskMedium termina seu processamento.
 *   6. TaskLow volta a executar e libera o semáforo.
 *   7. TaskHigh finalmente obtém o recurso e executa.
 *
 * Resultado esperado:
 *
 *   Prioridade inicial da TaskLow: 1
 *   Prioridade durante a disputa:  1
 *   Prioridade final da TaskLow:   1
 *
 *   Tempo de bloqueio da TaskHigh: aproximadamente 2900 ms.
 *
 * =====================================================================
 * EXPERIMENTO 2 - MUTEX
 * =====================================================================
 *
 * Neste experimento, o recurso compartilhado é protegido por um
 * mutex criado com xSemaphoreCreateMutex().
 *
 * Os mutexes do FreeRTOS implementam herança de prioridade.
 *
 * Sequência esperada:
 *
 *   1. TaskLow obtém o mutex.
 *   2. TaskHigh tenta obter o mutex e fica bloqueada.
 *   3. TaskLow herda temporariamente a prioridade da TaskHigh.
 *   4. TaskMedium fica pronta, mas não consegue interromper TaskLow.
 *   5. TaskLow termina seu processamento e libera o mutex.
 *   6. TaskLow retorna à sua prioridade original.
 *   7. TaskHigh obtém o mutex e executa.
 *   8. TaskMedium realiza seu processamento.
 *
 * Resultado esperado:
 *
 *   Prioridade inicial da TaskLow: 1
 *   Prioridade durante a disputa:  3
 *   Prioridade final da TaskLow:   1
 *
 *   Tempo de bloqueio da TaskHigh: aproximadamente 900 ms.
 *
 * =====================================================================
 * AMBIENTE DE DESENVOLVIMENTO
 * =====================================================================
 *
 * Sistema operacional: Linux / Ubuntu / WSL
 * Kernel:              FreeRTOS
 * Port:                POSIX_GCC
 * Compilador:          GCC
 * Ferramenta de build:  GNU Make
 *
 * Arquivos necessários:
 *
 *   main.c
 *   Makefile
 *   FreeRTOSConfig.h
 *
 * Estrutura do diretório:
 *
 *   Exemplo09_Mutex_PriorityInversion/
 *   |-- main.c
 *   |-- Makefile
 *   |-- FreeRTOSConfig.h
 *   |-- build/                  (criado automaticamente)
 *
 * =====================================================================
 * COMO COMPILAR E EXECUTAR
 * =====================================================================
 *
 * Acesse o diretório do Exemplo 09 pelo terminal do Ubuntu.
 *
 * ---------------------------------------------------------------------
 * OPÇÃO 1 - Executar utilizando SEMÁFORO BINÁRIO
 * ---------------------------------------------------------------------
 *
 * Compilar:
 *
 *   make USE_MUTEX=0
 *
 * Executar:
 *
 *   ./build/meu_exemplo9_priority_inversion
 *
 * Alternativamente, para compilar e executar em um único comando:
 *
 *   make binary
 *
 * ---------------------------------------------------------------------
 * OPÇÃO 2 - Executar utilizando MUTEX
 * ---------------------------------------------------------------------
 *
 * Compilar:
 *
 *   make USE_MUTEX=1
 *
 * Executar:
 *
 *   ./build/meu_exemplo9_priority_inversion
 *
 * Alternativamente, para compilar e executar em um único comando:
 *
 *   make mutex
 *
 * ---------------------------------------------------------------------
 * OPÇÃO 3 - Executar utilizando a configuração padrão
 * ---------------------------------------------------------------------
 *
 * Compilar:
 *
 *   make
 *
 * Executar:
 *
 *   ./build/meu_exemplo9_priority_inversion
 *
 * Ou simplesmente:
 *
 *   make run
 *
 * A configuração padrão utiliza o semáforo binário (USE_MUTEX=0).
 *
 * ---------------------------------------------------------------------
 * LIMPAR OS ARQUIVOS DE COMPILAÇÃO
 * ---------------------------------------------------------------------
 *
 *   make clean
 *
 * Esse comando remove o diretório build e os arquivos gerados.
 *
 * Não é necessário executar make clean entre os experimentos,
 * pois o Makefile recompila o programa a cada execução.
 *
 * ---------------------------------------------------------------------
 * ENCERRAR A EXECUÇÃO
 * ---------------------------------------------------------------------
 *
 *   Ctrl + C
 *
 * Após a conclusão das três tarefas, o escalonador do FreeRTOS
 * permanece ativo, executando a Idle Task.
 *
 * =====================================================================
 * CONFIGURAÇÃO DO FREERTOS
 * =====================================================================
 *
 * Verificar as seguintes opções no arquivo FreeRTOSConfig.h:
 *
 *   #define configUSE_PREEMPTION              1
 *   #define configUSE_MUTEXES                 1
 *   #define configUSE_TIME_SLICING            1
 *   #define configMAX_PRIORITIES              5
 *   #define configSUPPORT_DYNAMIC_ALLOCATION  1
 *
 *   #define INCLUDE_vTaskDelete               1
 *   #define INCLUDE_vTaskDelay                1
 *   #define INCLUDE_uxTaskPriorityGet         1
 *   #define INCLUDE_vTaskSuspend              1
 *
 * =====================================================================
 * PRINCIPAIS APIs UTILIZADAS
 * =====================================================================
 *
 * xTaskCreate()
 *   Cria uma tarefa do FreeRTOS.
 *
 * vTaskStartScheduler()
 *   Inicia o escalonador de tarefas.
 *
 * vTaskDelay()
 *   Coloca uma tarefa no estado BLOCKED durante determinado
 *   intervalo de tempo.
 *
 * vTaskDelete()
 *   Remove uma tarefa do sistema.
 *
 * xSemaphoreCreateBinary()
 *   Cria um semáforo binário sem herança de prioridade.
 *
 * xSemaphoreCreateMutex()
 *   Cria um mutex com herança de prioridade.
 *
 * xSemaphoreTake()
 *   Solicita acesso ao recurso compartilhado.
 *
 * xSemaphoreGive()
 *   Libera o recurso compartilhado.
 *
 * uxTaskPriorityGet()
 *   Retorna a prioridade atual de uma tarefa.
 *
 * xTaskGetTickCount()
 *   Retorna o contador de ticks do FreeRTOS.
 *
 * pdMS_TO_TICKS()
 *   Converte um intervalo em milissegundos para ticks.
 *
 * clock_gettime()
 *   Função POSIX utilizada para medir o tempo de CPU consumido
 *   pela thread que representa a tarefa FreeRTOS.
 *
 * =====================================================================
 * COMPARAÇÃO DOS RESULTADOS ESPERADOS
 * =====================================================================
 *
 * +--------------------------------+-------------+-----------+
 * | Característica                 | Sem. Binário| Mutex     |
 * +--------------------------------+-------------+-----------+
 * | Herança de prioridade          | Não         | Sim       |
 * | Prioridade inicial da TaskLow  | 1           | 1         |
 * | Prioridade durante a disputa   | 1           | 3         |
 * | Prioridade final da TaskLow    | 1           | 1         |
 * | Interferência da TaskMedium    | Sim         | Não       |
 * | Tempo de bloqueio da TaskHigh  | 2900 ms     | 900 ms    |
 * +--------------------------------+-------------+-----------+
 *
 * Redução teórica do tempo de bloqueio: aproximadamente 69%.
 *
 * =====================================================================
 * ATIVIDADES PROPOSTAS AOS ALUNOS
 * =====================================================================
 *
 * 1. Executar o programa utilizando semáforo binário.
 *
 * 2. Executar o programa utilizando mutex.
 *
 * 3. Comparar os tempos de bloqueio obtidos nos dois experimentos.
 *
 * 4. Identificar o momento em que a TaskLow herda a prioridade
 *    da TaskHigh.
 *
 * 5. Aumentar o tempo de processamento da TaskMedium de 2000 ms
 *    para 5000 ms e repetir os dois experimentos.
 *
 * 6. Remover a TaskMedium e verificar se ainda existe diferença
 *    significativa entre os tempos de bloqueio.
 *
 * 7. Substituir simularProcessamento() por vTaskDelay() e explicar
 *    por que o comportamento do sistema se modifica.
 *
 * 8. Explicar por que a inversão de prioridade pode provocar
 *    violações de deadlines em sistemas de tempo real.
 *
 * 9. Explicar por que a herança de prioridade minimiza, mas não
 *    elimina completamente o bloqueio da tarefa de alta prioridade.
 *
 * =====================================================================
 * OBSERVAÇÕES IMPORTANTES
 * =====================================================================
 *
 * A função simularProcessamento() utiliza CLOCK_THREAD_CPUTIME_ID
 * para medir o tempo efetivo de CPU consumido pela thread POSIX.
 *
 * Diferentemente de vTaskDelay(), essa função mantém a tarefa
 * disputando o processador, permitindo demonstrar o problema
 * da inversão de prioridade.
 *
 * Os tempos apresentados são estimativas teóricas, considerando
 * um escalonamento ideal e desconsiderando os overheads do sistema.
 *
 * Como o FreeRTOS está sendo executado sobre Linux/Ubuntu/WSL,
 * os resultados podem sofrer influência do sistema operacional
 * hospedeiro e apresentar variações entre as execuções.
 *
 * =====================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <unistd.h>

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* =====================================================================
 * CONFIGURAÇÃO DO EXPERIMENTO
 * =====================================================================
 *
 * Alterar USE_MUTEX para comparar os dois mecanismos.
 *
 * 0 - Semáforo binário: não possui herança de prioridade.
 * 1 - Mutex: possui herança de prioridade.
 *
 * O #ifndef permite também definir USE_MUTEX pelo Makefile.
 */

#ifndef USE_MUTEX
#define USE_MUTEX 0
#endif

/* Prioridades das tarefas */

#define PRIORITY_HIGH    3
#define PRIORITY_MEDIUM  2
#define PRIORITY_LOW     1

/* Descritor do recurso compartilhado.
 *
 * SemaphoreHandle_t é utilizado tanto para semáforos
 * quanto para mutexes no FreeRTOS.
 */

static SemaphoreHandle_t xRecurso = NULL;

/* =====================================================================
 * FUNÇÃO AUXILIAR: CONVERSÃO DE TICKS PARA MILISSEGUNDOS
 * =====================================================================
 */

static unsigned long ticksParaMs(TickType_t ticks)
{
    return (unsigned long)
           (((uint64_t)ticks * 1000) / configTICK_RATE_HZ);
}

/* =====================================================================
 * FUNÇÃO AUXILIAR: SIMULAÇÃO DE PROCESSAMENTO INTENSIVO
 * =====================================================================
 *
 * Esta função simula uma tarefa que precisa utilizar a CPU
 * durante determinado intervalo de tempo.
 *
 * IMPORTANTE:
 *
 * Não utilizamos vTaskDelay() nesta função, pois vTaskDelay()
 * colocaria a tarefa no estado BLOCKED, liberando o processador.
 *
 * Precisamos manter a tarefa executando para demonstrar
 * a disputa pelo processador e a inversão de prioridade.
 *
 * CLOCK_THREAD_CPUTIME_ID mede o tempo de CPU consumido
 * pela thread POSIX que representa a tarefa FreeRTOS.
 *
 * Dessa forma, períodos em que a tarefa é interrompida
 * por outra tarefa não são contabilizados como processamento.
 *
 * Esta abordagem é específica do ambiente POSIX.
 */

static void simularProcessamento(unsigned int tempoMs)
{
    struct timespec inicio;
    struct timespec atual;

    int64_t tempoDecorridoNs;

    /* Obtém o tempo inicial de CPU da thread */

    if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &inicio) != 0)
    {
        perror("clock_gettime");
        abort();
    }

    do
    {
        if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &atual) != 0)
        {
            perror("clock_gettime");
            abort();
        }

        /* Calcula o tempo de CPU decorrido em nanossegundos */

        tempoDecorridoNs =
            ((int64_t)atual.tv_sec - inicio.tv_sec)
            * 1000000000LL
            + atual.tv_nsec - inicio.tv_nsec;

    } while (tempoDecorridoNs <
             (int64_t)tempoMs * 1000000LL);
}

/* =====================================================================
 * TASK LOW - TAREFA DE BAIXA PRIORIDADE
 * =====================================================================
 *
 * Responsabilidades:
 *
 * 1. Obter o recurso compartilhado.
 * 2. Simular processamento durante 1000 ms de CPU.
 * 3. Verificar sua prioridade durante o processamento.
 * 4. Liberar o recurso.
 */

static void vTaskLow(void *pvParameters)
{
    (void)pvParameters;

    printf("[%lu ms] LOW: tentando obter recurso.\n",
           ticksParaMs(xTaskGetTickCount()));

    /* Solicita acesso ao recurso compartilhado.
     *
     * portMAX_DELAY indica que a tarefa pode aguardar
     * indefinidamente, conforme a configuração do kernel.
     */

    if (xSemaphoreTake(xRecurso, portMAX_DELAY) == pdTRUE)
    {
        printf("[%lu ms] LOW: recurso obtido.\n",
               ticksParaMs(xTaskGetTickCount()));

        printf("LOW: prioridade inicial = %u\n",
               (unsigned int)uxTaskPriorityGet(NULL));

        /*
         * Primeira etapa do processamento.
         *
         * Durante esta etapa, TaskHigh será ativada
         * e tentará obter o mesmo recurso.
         */

        simularProcessamento(300);

        /*
         * Se estivermos utilizando mutex, a prioridade
         * da TaskLow deverá ter sido elevada para 3.
         *
         * Se estivermos utilizando semáforo binário,
         * a prioridade permanecerá igual a 1.
         */

        printf("[%lu ms] LOW: prioridade atual = %u\n",
               ticksParaMs(xTaskGetTickCount()),
               (unsigned int)uxTaskPriorityGet(NULL));

        /* Continua o processamento por mais 700 ms de CPU */

        simularProcessamento(700);

        printf("[%lu ms] LOW: liberando recurso.\n",
               ticksParaMs(xTaskGetTickCount()));

        /*
         * Libera o recurso compartilhado.
         *
         * No caso do mutex, o FreeRTOS restaura
         * a prioridade original da tarefa neste cenário.
         */

        xSemaphoreGive(xRecurso);

        printf("[%lu ms] LOW: prioridade final = %u\n",
               ticksParaMs(xTaskGetTickCount()),
               (unsigned int)uxTaskPriorityGet(NULL));
    }

    /*
     * Encerra a própria tarefa.
     *
     * Uma tarefa FreeRTOS não deve simplesmente
     * retornar de sua função.
     */

    vTaskDelete(NULL);
}

/* =====================================================================
 * TASK MEDIUM - TAREFA DE PRIORIDADE INTERMEDIÁRIA
 * =====================================================================
 *
 * Esta tarefa NÃO utiliza o recurso compartilhado.
 *
 * Seu objetivo é disputar o processador com a TaskLow,
 * provocando a inversão de prioridade quando utilizamos
 * um semáforo binário.
 */

static void vTaskMedium(void *pvParameters)
{
    (void)pvParameters;

    /*
     * Aguarda 200 ms antes de iniciar.
     *
     * Isso permite que TaskLow obtenha o recurso
     * e TaskHigh fique bloqueada antes de TaskMedium
     * começar seu processamento.
     */

    vTaskDelay(pdMS_TO_TICKS(200));

    printf("[%lu ms] MEDIUM: iniciando processamento.\n",
           ticksParaMs(xTaskGetTickCount()));

    /*
     * Simula 2000 ms de processamento intensivo.
     *
     * Sem herança de prioridade, TaskMedium impede
     * que TaskLow execute durante esse intervalo.
     */

    simularProcessamento(2000);

    printf("[%lu ms] MEDIUM: processamento concluido.\n",
           ticksParaMs(xTaskGetTickCount()));

    /* Encerra a tarefa */

    vTaskDelete(NULL);
}

/* =====================================================================
 * TASK HIGH - TAREFA DE ALTA PRIORIDADE
 * =====================================================================
 *
 * Responsabilidades:
 *
 * 1. Aguardar 100 ms.
 * 2. Solicitar o recurso compartilhado.
 * 3. Medir quanto tempo ficou esperando.
 * 4. Executar sua seção crítica.
 * 5. Liberar o recurso.
 */

static void vTaskHigh(void *pvParameters)
{
    (void)pvParameters;

    TickType_t xInicio;
    TickType_t xFim;
    TickType_t xTempoEspera;

    /*
     * Aguarda 100 ms para permitir que TaskLow
     * obtenha primeiro o recurso compartilhado.
     */

    vTaskDelay(pdMS_TO_TICKS(100));

    printf("[%lu ms] HIGH: tentando obter recurso.\n",
           ticksParaMs(xTaskGetTickCount()));

    /* Registra o instante em que solicita o recurso */

    xInicio = xTaskGetTickCount();

    /*
     * Tenta obter o recurso.
     *
     * Como TaskLow já possui o recurso, TaskHigh
     * deverá entrar no estado BLOCKED.
     */

    if (xSemaphoreTake(xRecurso, portMAX_DELAY) == pdTRUE)
    {
        /* Registra o instante em que conseguiu o recurso */

        xFim = xTaskGetTickCount();

        /* Calcula o tempo total de espera */

        xTempoEspera = xFim - xInicio;

        printf("[%lu ms] HIGH: recurso obtido!\n",
               ticksParaMs(xFim));

        printf("\n");
        printf("========================================\n");
        printf(" RESULTADO DO EXPERIMENTO\n");
        printf("========================================\n");

#if USE_MUTEX

        printf("Mecanismo: MUTEX\n");
        printf("Heranca de prioridade: SIM\n");

#else

        printf("Mecanismo: SEMAFORO BINARIO\n");
        printf("Heranca de prioridade: NAO\n");

#endif

        printf("Tempo de espera: %lu ticks\n",
               (unsigned long)xTempoEspera);

        printf("Tempo de espera: %lu ms\n",
               ticksParaMs(xTempoEspera));

        printf("========================================\n\n");

        /* Executa sua seção crítica */

        simularProcessamento(100);

        /* Libera o recurso compartilhado */

        xSemaphoreGive(xRecurso);

        printf("[%lu ms] HIGH: recurso liberado.\n",
               ticksParaMs(xTaskGetTickCount()));
    }

    /* Encerra a tarefa */

    vTaskDelete(NULL);
}

/* =====================================================================
 * IMPLEMENTAÇÕES AUXILIARES DO FREERTOS
 * =====================================================================
 *
 * Estas funções são necessárias de acordo com as opções
 * habilitadas no FreeRTOSConfig.h dos exemplos anteriores.
 */

void vApplicationMallocFailedHook(void)
{
    fprintf(stderr, "ERRO: falha na alocacao de memoria!\n");

    abort();
}

void vAssertCalled(const char * const pcFileName,
                   unsigned long ulLine)
{
    fprintf(stderr, "ASSERT falhou em %s:%lu\n",
            pcFileName, ulLine);

    abort();
}

void vApplicationTickHook(void)
{
    /* Nenhuma ação adicional neste exemplo. */
}

void vApplicationIdleHook(void)
{
    /* Nenhuma ação adicional neste exemplo. */
}

void vApplicationDaemonTaskStartupHook(void)
{
    /* Nenhuma ação adicional neste exemplo. */
}

/* Memória estática para a Idle Task */

void vApplicationGetIdleTaskMemory(
    StaticTask_t **ppxIdleTaskTCBBuffer,
    StackType_t **ppxIdleTaskStackBuffer,
    uint32_t *pulIdleTaskStackSize)
{
    static StaticTask_t xIdleTaskTCB;

    static StackType_t
        uxIdleTaskStack[configMINIMAL_STACK_SIZE];

    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;
    *ppxIdleTaskStackBuffer = uxIdleTaskStack;
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

/* Memória estática para a Timer Service Task */

void vApplicationGetTimerTaskMemory(
    StaticTask_t **ppxTimerTaskTCBBuffer,
    StackType_t **ppxTimerTaskStackBuffer,
    uint32_t *pulTimerTaskStackSize)
{
    static StaticTask_t xTimerTaskTCB;

    static StackType_t
        uxTimerTaskStack[configTIMER_TASK_STACK_DEPTH];

    *ppxTimerTaskTCBBuffer = &xTimerTaskTCB;
    *ppxTimerTaskStackBuffer = uxTimerTaskStack;
    *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
}

/* =====================================================================
 * PROGRAMA PRINCIPAL
 * =====================================================================
 */

int main(void)
{
    /* Desabilita o buffer de saída para facilitar
     * a visualização imediata das mensagens.
     */

    setvbuf(stdout, NULL, _IONBF, 0);

    printf("========================================\n");
    printf(" FreeRTOS - Exemplo 09\n");
    printf(" Inversao de Prioridade\n");
    printf("========================================\n");

#if USE_MUTEX

    /*
     * Cria um mutex.
     *
     * O mutex é criado inicialmente disponível
     * e possui herança de prioridade.
     */

    xRecurso = xSemaphoreCreateMutex();

    printf("Modo: MUTEX\n");

#else

    /*
     * Cria um semáforo binário.
     *
     * Não possui herança de prioridade.
     */

    xRecurso = xSemaphoreCreateBinary();

    printf("Modo: SEMAFORO BINARIO\n");

#endif

    /* Verifica se o recurso foi criado corretamente */

    if (xRecurso == NULL)
    {
        fprintf(stderr, "Erro ao criar recurso!\n");

        return EXIT_FAILURE;
    }

#if !USE_MUTEX

    /*
     * Diferentemente do mutex, o semáforo criado
     * com xSemaphoreCreateBinary() começa indisponível.
     *
     * Precisamos executar xSemaphoreGive() para
     * disponibilizar inicialmente o recurso.
     */

    xSemaphoreGive(xRecurso);

#endif

    /* Cria as três tarefas e verifica os retornos */

    if (xTaskCreate(vTaskLow,
                    "TaskLow",
                    1024,
                    NULL,
                    PRIORITY_LOW,
                    NULL) != pdPASS)
    {
        return EXIT_FAILURE;
    }

    if (xTaskCreate(vTaskMedium,
                    "TaskMedium",
                    1024,
                    NULL,
                    PRIORITY_MEDIUM,
                    NULL) != pdPASS)
    {
        return EXIT_FAILURE;
    }

    if (xTaskCreate(vTaskHigh,
                    "TaskHigh",
                    1024,
                    NULL,
                    PRIORITY_HIGH,
                    NULL) != pdPASS)
    {
        return EXIT_FAILURE;
    }

    /* Inicia o escalonador do FreeRTOS */

    vTaskStartScheduler();

    /* Se retornar, o escalonador foi encerrado
     * ou não conseguiu iniciar corretamente.
     */

    return EXIT_FAILURE;
}
