/*
 * =====================================================================
 * FREERTOS - EXEMPLO 10
 * ANÁLISE TEMPORAL DE TAREFAS: RESPONSE TIME, JITTER, BCET E WCET
 * =====================================================================
 *
 * DESCRIÇÃO:
 *
 * Este exemplo demonstra como implementar tarefas periódicas
 * no FreeRTOS e analisar seu comportamento temporal.
 *
 * São utilizadas três tarefas com diferentes prioridades,
 * períodos e cargas de processamento.
 *
 * O programa permite medir:
 *
 *   - Tempo efetivo de processamento (CPU Time).
 *   - Tempo decorrido durante a execução (Elapsed Time).
 *   - Tempo de resposta (Response Time).
 *   - Latência de escalonamento (Scheduling Latency).
 *   - Jitter entre ativações consecutivas.
 *   - Menor tempo de CPU observado (BCET observado).
 *   - Maior tempo de CPU observado (WCET observado).
 *   - Violações de deadline (Deadline Miss).
 *
 * =====================================================================
 * ORGANIZAÇÃO DAS TAREFAS
 * =====================================================================
 *
 * +--------+------------+---------+----------+----------+
 * | Tarefa | Prioridade | Período | CPU Time | Deadline |
 * +--------+------------+---------+----------+----------+
 * | TaskA  |     3      | 100 ms  |  20 ms   | 100 ms   |
 * | TaskB  |     2      | 250 ms  |  50 ms   | 250 ms   |
 * | TaskC  |     1      | 500 ms  | 100 ms   | 500 ms   |
 * +--------+------------+---------+----------+----------+
 *
 * Utilização teórica da CPU:
 *
 *   U = 20/100 + 50/250 + 100/500
 *   U = 0.6 = 60%
 *
 * As prioridades seguem o princípio Rate Monotonic:
 * quanto menor o período, maior a prioridade.
 *
 * =====================================================================
 * MODOS DE EXECUÇÃO
 * =====================================================================
 *
 * USE_DELAY_UNTIL = 1:
 *
 *   Utiliza vTaskDelayUntil().
 *   Mantém uma referência temporal periódica absoluta.
 *   Evita o acúmulo de atrasos entre ativações.
 *
 * USE_DELAY_UNTIL = 0:
 *
 *   Utiliza vTaskDelay().
 *   O atraso é contado a partir da chamada da função.
 *   O intervalo entre ativações inclui o processamento.
 *   Pode provocar desvio temporal acumulado (drift).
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
 * =====================================================================
 * COMO COMPILAR E EXECUTAR
 * =====================================================================
 *
 * Acesse o diretório do Exemplo 10 pelo terminal.
 *
 * EXPERIMENTO 1 - Tarefas periódicas com vTaskDelayUntil()
 *
 *   Compilar:
 *
 *       make USE_DELAY_UNTIL=1
 *
 *   Executar:
 *
 *       ./build/meu_exemplo10_timing_analysis
 *
 *   Ou compilar e executar em um único comando:
 *
 *       make periodic
 *
 * EXPERIMENTO 2 - Tarefas utilizando vTaskDelay()
 *
 *   Compilar:
 *
 *       make USE_DELAY_UNTIL=0
 *
 *   Executar:
 *
 *       ./build/meu_exemplo10_timing_analysis
 *
 *   Ou compilar e executar em um único comando:
 *
 *       make relative
 *
 * CONFIGURAÇÃO PADRÃO:
 *
 *       make run
 *
 *   Utiliza vTaskDelayUntil().
 *
 * LIMPAR OS ARQUIVOS DE COMPILAÇÃO:
 *
 *       make clean
 *
 * ENCERRAR A EXECUÇÃO:
 *
 *       Ctrl + C
 *
 * =====================================================================
 * EQUAÇÕES UTILIZADAS
 * =====================================================================
 *
 * Tempo de resposta:
 *
 *   R = FinishTime - ReleaseTime
 *
 * Latência de escalonamento:
 *
 *   L = StartTime - ReleaseTime
 *
 * Tempo decorrido:
 *
 *   E = FinishTime - StartTime
 *
 * Jitter de início entre ativações consecutivas:
 *
 *   J = |(StartTimeAtual - StartTimeAnterior) - Period|
 *
 * Violação de deadline:
 *
 *   ResponseTime > Deadline
 *
 * =====================================================================
 * INSTRUMENTAÇÃO TEMPORAL
 * =====================================================================
 *
 * xTaskGetTickCount():
 *
 *   Obtém o contador de ticks do FreeRTOS.
 *   Utilizado para medir os instantes de início, conclusão
 *   e liberação nominal das tarefas.
 *
 * clock_gettime(CLOCK_MONOTONIC):
 *
 *   Obtém o tempo monotônico com maior resolução.
 *   Utilizado para medir o tempo decorrido.
 *
 * clock_gettime(CLOCK_THREAD_CPUTIME_ID):
 *
 *   Mede o tempo de CPU consumido pela thread POSIX.
 *   Permite distinguir processamento efetivo de períodos
 *   de preempção ou espera pelo processador.
 *
 * =====================================================================
 * OBSERVAÇÕES IMPORTANTES
 * =====================================================================
 *
 * O maior tempo de execução observado experimentalmente
 * não constitui uma garantia formal de WCET.
 *
 * Como este exemplo utiliza FreeRTOS sobre Linux/WSL,
 * as medições sofrem influência do sistema hospedeiro.
 *
 * As medições por ticks possuem resolução limitada pela
 * frequência configurada em configTICK_RATE_HZ.
 *
 * =====================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#include "FreeRTOS.h"
#include "task.h"

/* =====================================================================
 * CONFIGURAÇÃO DO EXPERIMENTO
 * =====================================================================
 *
 * 1 - Utiliza vTaskDelayUntil().
 * 0 - Utiliza vTaskDelay().
 *
 * O valor pode ser definido pelo Makefile.
 */

#ifndef USE_DELAY_UNTIL
#define USE_DELAY_UNTIL 1
#endif

/* Quantidade de ativações antes de apresentar as estatísticas */

#define NUM_AMOSTRAS 10

/* Configuração da TaskA */

#define TASK_A_PERIOD_MS    100
#define TASK_A_CPU_MS        20
#define TASK_A_PRIORITY       3

/* Configuração da TaskB */

#define TASK_B_PERIOD_MS    250
#define TASK_B_CPU_MS        50
#define TASK_B_PRIORITY       2

/* Configuração da TaskC */

#define TASK_C_PERIOD_MS    500
#define TASK_C_CPU_MS       100
#define TASK_C_PRIORITY       1

/* =====================================================================
 * ESTRUTURA DE CONFIGURAÇÃO DAS TAREFAS
 * =====================================================================
 *
 * Utilizamos uma estrutura para armazenar os parâmetros
 * de cada tarefa.
 *
 * Dessa forma, uma única função pode implementar todas
 * as tarefas periódicas do experimento.
 */

typedef struct
{
    const char *nome;

    uint32_t periodoMs;

    uint32_t processamentoMs;

    uint32_t deadlineMs;

} TaskConfig_t;

/* Parâmetros individuais de cada tarefa */

static TaskConfig_t xConfigTaskA =
{
    "TaskA",
    TASK_A_PERIOD_MS,
    TASK_A_CPU_MS,
    TASK_A_PERIOD_MS
};

static TaskConfig_t xConfigTaskB =
{
    "TaskB",
    TASK_B_PERIOD_MS,
    TASK_B_CPU_MS,
    TASK_B_PERIOD_MS
};

static TaskConfig_t xConfigTaskC =
{
    "TaskC",
    TASK_C_PERIOD_MS,
    TASK_C_CPU_MS,
    TASK_C_PERIOD_MS
};

/* =====================================================================
 * ESTRUTURA PARA ARMAZENAMENTO DAS ESTATÍSTICAS
 * =====================================================================
 */

typedef struct
{
    uint32_t amostras;

    uint32_t deadlineMisses;

    double cpuMin;

    double cpuMax;

    double cpuTotal;

    double respostaMax;

    double respostaTotal;

    double jitterMax;

    double latenciaMax;

} TaskStats_t;

/* =====================================================================
 * INSTANTE DE REFERÊNCIA DO EXPERIMENTO
 * =====================================================================
 *
 * Todas as tarefas utilizarão a mesma referência inicial
 * para organizar suas liberações periódicas.
 */

static TickType_t xReferenciaInicial;

/* =====================================================================
 * FUNÇÃO AUXILIAR: CONVERTER TICKS PARA MILISSEGUNDOS
 * =====================================================================
 */

static double ticksParaMs(TickType_t ticks)
{
    return ((double)ticks * 1000.0) /
           configTICK_RATE_HZ;
}

/* =====================================================================
 * FUNÇÃO AUXILIAR: OBTER TEMPO EM NANOSSEGUNDOS
 * =====================================================================
 *
 * clockId define qual relógio POSIX será utilizado.
 *
 * CLOCK_MONOTONIC:
 *   Mede o tempo decorrido independentemente de alterações
 *   no relógio de calendário do sistema.
 *
 * CLOCK_THREAD_CPUTIME_ID:
 *   Mede o tempo de CPU consumido pela thread atual.
 */

static uint64_t obterTempoNs(clockid_t clockId)
{
    struct timespec tempo;

    if (clock_gettime(clockId, &tempo) != 0)
    {
        perror("clock_gettime");

        abort();
    }

    return ((uint64_t)tempo.tv_sec * 1000000000ULL)
           + (uint64_t)tempo.tv_nsec;
}

/* =====================================================================
 * FUNÇÃO AUXILIAR: SIMULAR PROCESSAMENTO
 * =====================================================================
 *
 * Esta função mantém a tarefa utilizando o processador
 * até consumir o tempo de CPU solicitado.
 *
 * Não utilizamos vTaskDelay(), pois essa função colocaria
 * a tarefa no estado BLOCKED.
 *
 * CLOCK_THREAD_CPUTIME_ID permite que o processamento
 * continue até atingir a quantidade de CPU desejada,
 * mesmo que a tarefa seja interrompida por outra tarefa.
 */

static void simularProcessamento(uint32_t tempoMs)
{
    uint64_t inicio;

    uint64_t duracaoNs;

    inicio = obterTempoNs(CLOCK_THREAD_CPUTIME_ID);

    duracaoNs = (uint64_t)tempoMs * 1000000ULL;

    while ((obterTempoNs(CLOCK_THREAD_CPUTIME_ID)
            - inicio) < duracaoNs)
    {
        /*
         * Loop de processamento intensivo.
         *
         * A tarefa permanece executando ou pronta,
         * podendo sofrer preempção pelo FreeRTOS.
         */
    }
}

/* =====================================================================
 * FUNÇÃO AUXILIAR: INICIALIZAR ESTATÍSTICAS
 * =====================================================================
 */

static void inicializarEstatisticas(TaskStats_t *stats)
{
    stats->amostras = 0;

    stats->deadlineMisses = 0;

    stats->cpuMin = 0.0;

    stats->cpuMax = 0.0;

    stats->cpuTotal = 0.0;

    stats->respostaMax = 0.0;

    stats->respostaTotal = 0.0;

    stats->jitterMax = 0.0;

    stats->latenciaMax = 0.0;
}

/* =====================================================================
 * FUNÇÃO AUXILIAR: ATUALIZAR ESTATÍSTICAS
 * =====================================================================
 */

static void atualizarEstatisticas(
    TaskStats_t *stats,
    double cpuMs,
    double respostaMs,
    double jitterMs,
    double latenciaMs,
    uint32_t deadlineMs)
{
    /*
     * Atualiza o menor tempo de CPU observado.
     */

    if (stats->amostras == 0 ||
        cpuMs < stats->cpuMin)
    {
        stats->cpuMin = cpuMs;
    }

    /*
     * Atualiza o maior tempo de CPU observado.
     */

    if (cpuMs > stats->cpuMax)
    {
        stats->cpuMax = cpuMs;
    }

    /*
     * Atualiza o maior tempo de resposta.
     */

    if (respostaMs > stats->respostaMax)
    {
        stats->respostaMax = respostaMs;
    }

    /*
     * Atualiza o maior jitter observado.
     */

    if (jitterMs > stats->jitterMax)
    {
        stats->jitterMax = jitterMs;
    }

    /*
     * Atualiza a maior latência de escalonamento.
     */

    if (latenciaMs > stats->latenciaMax)
    {
        stats->latenciaMax = latenciaMs;
    }

    /*
     * Verifica se houve violação de deadline.
     */

    if (respostaMs > deadlineMs)
    {
        stats->deadlineMisses++;
    }

    /*
     * Acumula os tempos para calcular as médias.
     */

    stats->cpuTotal += cpuMs;

    stats->respostaTotal += respostaMs;

    stats->amostras++;
}

/* =====================================================================
 * FUNÇÃO AUXILIAR: APRESENTAR ESTATÍSTICAS
 * =====================================================================
 */

static void apresentarEstatisticas(
    const TaskConfig_t *config,
    const TaskStats_t *stats)
{
    /*
     * Evita divisão por zero.
     */

    if (stats->amostras == 0)
    {
        return;
    }

    /*
     * Uma única chamada de printf reduz a possibilidade
     * de intercalar linhas de diferentes tarefas.
     */

    printf(
        "\n"
        "============================================\n"
        " ESTATISTICAS - %s\n"
        "============================================\n"
        "Prioridade:          %u\n"
        "Periodo:             %u ms\n"
        "Deadline:            %u ms\n"
        "Amostras:            %u\n"
        "BCET observado:      %.3f ms\n"
        "CPU medio:           %.3f ms\n"
        "WCET observado:      %.3f ms\n"
        "Resposta media:      %.3f ms\n"
        "Resposta maxima:     %.3f ms\n"
        "Jitter maximo:       %.3f ms\n"
        "Latencia maxima:     %.3f ms\n"
        "Deadline misses:     %u\n"
        "============================================\n\n",

        config->nome,

        (unsigned int)uxTaskPriorityGet(NULL),

        (unsigned int)config->periodoMs,

        (unsigned int)config->deadlineMs,

        (unsigned int)stats->amostras,

        stats->cpuMin,

        stats->cpuTotal / stats->amostras,

        stats->cpuMax,

        stats->respostaTotal / stats->amostras,

        stats->respostaMax,

        stats->jitterMax,

        stats->latenciaMax,

        (unsigned int)stats->deadlineMisses
    );
}

/* =====================================================================
 * FUNÇÃO PRINCIPAL DAS TAREFAS PERIÓDICAS
 * =====================================================================
 *
 * Esta mesma função é utilizada pelas três tarefas.
 *
 * Cada tarefa recebe seus parâmetros através de
 * pvParameters, argumento da função xTaskCreate().
 */

static void vTaskPeriodica(void *pvParameters)
{
    /*
     * Recupera a configuração individual da tarefa.
     */

    const TaskConfig_t *config =
        (const TaskConfig_t *)pvParameters;

    /*
     * Cada tarefa possui suas próprias estatísticas.
     *
     * Essas variáveis são locais e pertencem à respectiva
     * instância da tarefa.
     */

    TaskStats_t stats;

    inicializarEstatisticas(&stats);

    /* Período da tarefa convertido para ticks */

    const TickType_t xPeriodo =
        pdMS_TO_TICKS(config->periodoMs);

    /* Instantes temporais utilizados nas medições */

    TickType_t xLiberacao;

    TickType_t xInicio;

    TickType_t xFim;

    /*
     * Referência utilizada por vTaskDelayUntil().
     */

    TickType_t xUltimaAtivacao =
        xReferenciaInicial;

    /*
     * Instantes de início medidos com CLOCK_MONOTONIC.
     *
     * Utilizados para calcular o jitter entre ativações.
     */

    uint64_t inicioAnteriorNs = 0;

    uint64_t inicioWallNs;

    uint64_t fimWallNs;

    uint64_t inicioCpuNs;

    uint64_t fimCpuNs;

    /* Resultados das medições */

    double cpuMs;

    double elapsedMs;

    double respostaMs;

    double latenciaMs;

    double jitterMs;

    /* Contador de ativações */

    uint32_t ativacao = 0;

    /*
     * Define a primeira liberação nominal.
     */

    xLiberacao = xReferenciaInicial;

    /* Verifica se o período é representável em ticks */

    configASSERT(xPeriodo > 0);

    /* Loop principal da tarefa */

    for (;;)
    {
        ativacao++;

        /* =============================================================
         * ETAPA 1 - REGISTRAR O INÍCIO DA EXECUÇÃO
         * =============================================================
         */

        xInicio = xTaskGetTickCount();

        inicioWallNs =
            obterTempoNs(CLOCK_MONOTONIC);

        inicioCpuNs =
            obterTempoNs(CLOCK_THREAD_CPUTIME_ID);

        /* =============================================================
         * ETAPA 2 - SIMULAR A CARGA DE PROCESSAMENTO
         * =============================================================
         */

        simularProcessamento(
            config->processamentoMs);

        /* =============================================================
         * ETAPA 3 - REGISTRAR O FINAL DA EXECUÇÃO
         * =============================================================
         */

        fimCpuNs =
            obterTempoNs(CLOCK_THREAD_CPUTIME_ID);

        fimWallNs =
            obterTempoNs(CLOCK_MONOTONIC);

        xFim = xTaskGetTickCount();

        /* =============================================================
         * ETAPA 4 - CALCULAR OS PARÂMETROS TEMPORAIS
         * =============================================================
         */

        /*
         * Tempo efetivo de CPU.
         *
         * Não contabiliza os períodos em que a thread
         * não estava utilizando o processador.
         */

        cpuMs =
            (fimCpuNs - inicioCpuNs) / 1000000.0;

        /*
         * Tempo decorrido entre início e conclusão.
         *
         * Pode incluir preempções e interferências
         * do sistema operacional hospedeiro.
         */

        elapsedMs =
            (fimWallNs - inicioWallNs) / 1000000.0;

        /*
         * Tempo de resposta.
         *
         * R = FinishTime - ReleaseTime
         */

        respostaMs =
            ticksParaMs(xFim - xLiberacao);

        /*
         * Latência de escalonamento.
         *
         * L = StartTime - ReleaseTime
         */

        latenciaMs =
            ticksParaMs(xInicio - xLiberacao);

        /*
         * Jitter de início.
         *
         * Compara o intervalo real entre dois inícios
         * consecutivos com o período nominal.
         */

        jitterMs = 0.0;

        if (inicioAnteriorNs != 0)
        {
            double intervaloMs =
                (inicioWallNs - inicioAnteriorNs)
                / 1000000.0;

            jitterMs =
                intervaloMs - config->periodoMs;

            /* Calcula o valor absoluto */

            if (jitterMs < 0.0)
            {
                jitterMs = -jitterMs;
            }
        }

        inicioAnteriorNs = inicioWallNs;

        /* =============================================================
         * ETAPA 5 - ATUALIZAR AS ESTATÍSTICAS
         * =============================================================
         */

        atualizarEstatisticas(
            &stats,
            cpuMs,
            respostaMs,
            jitterMs,
            latenciaMs,
            config->deadlineMs
        );

        /* =============================================================
         * ETAPA 6 - APRESENTAR AS MEDIÇÕES
         * =============================================================
         */

        printf(
            "[%s] Job=%u | "
            "Tick=%lu | "
            "CPU=%.2f ms | "
            "Elapsed=%.2f ms | "
            "Response=%.2f ms | "
            "Latency=%.2f ms | "
            "Jitter=%.2f ms | "
            "%s\n",

            config->nome,

            (unsigned int)ativacao,

            (unsigned long)xInicio,

            cpuMs,

            elapsedMs,

            respostaMs,

            latenciaMs,

            jitterMs,

            respostaMs > config->deadlineMs
                ? "DEADLINE MISS"
                : "OK"
        );

        /*
         * A cada NUM_AMOSTRAS ativações, apresenta
         * as estatísticas acumuladas.
         */

        if ((ativacao % NUM_AMOSTRAS) == 0)
        {
            apresentarEstatisticas(
                config,
                &stats
            );
        }

        /* =============================================================
         * ETAPA 7 - AGUARDAR A PRÓXIMA ATIVAÇÃO
         * =============================================================
         */

#if USE_DELAY_UNTIL

        /*
         * MODO 1 - vTaskDelayUntil()
         *
         * A próxima liberação é calculada a partir
         * da referência temporal anterior.
         *
         * Release(k+1) = Release(k) + Period
         *
         * O tempo gasto no processamento não é
         * acrescentado ao período nominal.
         */

        vTaskDelayUntil(
            &xUltimaAtivacao,
            xPeriodo
        );

        /*
         * A API atualiza xUltimaAtivacao para o
         * instante nominal da próxima liberação.
         */

        xLiberacao = xUltimaAtivacao;

#else

        /*
         * MODO 2 - vTaskDelay()
         *
         * A tarefa aguarda um período contado a
         * partir do momento atual.
         *
         * O intervalo entre ativações inclui o
         * processamento e o atraso solicitado.
         *
         * Isso provoca desvio em relação à
         * periodicidade nominal desejada.
         */

        xLiberacao =
            xTaskGetTickCount() + xPeriodo;

        vTaskDelay(xPeriodo);

#endif

    }
}

/* =====================================================================
 * IMPLEMENTAÇÕES AUXILIARES DO FREERTOS
 * =====================================================================
 */

void vApplicationMallocFailedHook(void)
{
    fprintf(stderr,
            "ERRO: falha na alocacao de memoria!\n");

    abort();
}

void vAssertCalled(
    const char * const pcFileName,
    unsigned long ulLine)
{
    fprintf(stderr,
            "ASSERT falhou em %s:%lu\n",
            pcFileName,
            ulLine);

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

/* Memória estática da Idle Task */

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

/* Memória estática da Timer Service Task */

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

    *pulTimerTaskStackSize =
        configTIMER_TASK_STACK_DEPTH;
}

/* =====================================================================
 * PROGRAMA PRINCIPAL
 * =====================================================================
 */

int main(void)
{
    /*
     * Desabilita o buffer da saída padrão.
     */

    setvbuf(stdout, NULL, _IONBF, 0);

    printf(
        "============================================\n"
        " FREERTOS - EXEMPLO 10\n"
        " ANALISE TEMPORAL DE TAREFAS\n"
        "============================================\n"
    );

#if USE_DELAY_UNTIL

    printf("Modo: vTaskDelayUntil()\n");

#else

    printf("Modo: vTaskDelay()\n");

#endif

    printf(
        "Frequencia do tick: %lu Hz\n",
        (unsigned long)configTICK_RATE_HZ
    );

    printf(
        "Resolucao do tick: %.3f ms\n\n",
        1000.0 / configTICK_RATE_HZ
    );

    /*
     * Referência comum de liberação das tarefas.
     *
     * O contador de ticks é inicializado antes
     * do início do escalonador.
     */

    xReferenciaInicial =
        (TickType_t)configINITIAL_TICK_COUNT;

    /* =============================================================
     * CRIAÇÃO DA TASK A
     * =============================================================
     */

    if (xTaskCreate(
            vTaskPeriodica,
            "TaskA",
            1024,
            &xConfigTaskA,
            TASK_A_PRIORITY,
            NULL) != pdPASS)
    {
        fprintf(stderr,
                "Erro ao criar TaskA!\n");

        return EXIT_FAILURE;
    }

    /* =============================================================
     * CRIAÇÃO DA TASK B
     * =============================================================
     */

    if (xTaskCreate(
            vTaskPeriodica,
            "TaskB",
            1024,
            &xConfigTaskB,
            TASK_B_PRIORITY,
            NULL) != pdPASS)
    {
        fprintf(stderr,
                "Erro ao criar TaskB!\n");

        return EXIT_FAILURE;
    }

    /* =============================================================
     * CRIAÇÃO DA TASK C
     * =============================================================
     */

    if (xTaskCreate(
            vTaskPeriodica,
            "TaskC",
            1024,
            &xConfigTaskC,
            TASK_C_PRIORITY,
            NULL) != pdPASS)
    {
        fprintf(stderr,
                "Erro ao criar TaskC!\n");

        return EXIT_FAILURE;
    }

    /* =============================================================
     * INICIALIZAÇÃO DO ESCALONADOR
     * =============================================================
     */

    vTaskStartScheduler();

    /*
     * Normalmente, o escalonador não retorna.
     */

    fprintf(stderr,
            "Erro ao iniciar o escalonador!\n");

    return EXIT_FAILURE;
}
