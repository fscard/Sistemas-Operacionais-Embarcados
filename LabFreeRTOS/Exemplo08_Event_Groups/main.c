#include <stdio.h>
#include <unistd.h>   // para usleep() no port POSIX

#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"

/* =======================================================================
 * Exemplo 08 – Sincronização com Event Groups
 * Demonstra como múltiplas tasks podem sinalizar eventos para uma task
 * central que espera todos os eventos ocorrerem.
 * ======================================================================= */

/* Bits de evento */
#define EVENTO_SENSOR_A   (1 << 0)
#define EVENTO_SENSOR_B   (1 << 1)
#define EVENTO_SENSOR_C   (1 << 2)

/* Handle do Event Group */
EventGroupHandle_t xEventos = NULL;

/* ---------- Task Sensor A ---------- */
void vTaskSensorA(void *pvParameters)
{
    (void) pvParameters;

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
        printf("[Sensor A] Medição concluída!\n");

        /* Seta o bit correspondente */
        xEventGroupSetBits(xEventos, EVENTO_SENSOR_A);
    }
}

/* ---------- Task Sensor B ---------- */
void vTaskSensorB(void *pvParameters)
{
    (void) pvParameters;

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(1500));
        printf("[Sensor B] Medição concluída!\n");

        xEventGroupSetBits(xEventos, EVENTO_SENSOR_B);
    }
}

/* ---------- Task Sensor C ---------- */
void vTaskSensorC(void *pvParameters)
{
    (void) pvParameters;

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(2500));
        printf("[Sensor C] Medição concluída!\n");

        xEventGroupSetBits(xEventos, EVENTO_SENSOR_C);
    }
}

/* ---------- Task Central ---------- */
void vTaskCentral(void *pvParameters)
{
    (void) pvParameters;
    EventBits_t bitsRecebidos;

    for (;;)
    {
        /* Espera até que TODOS os sensores tenham sinalizado */
        bitsRecebidos = xEventGroupWaitBits(
                            xEventos,
                            EVENTO_SENSOR_A | EVENTO_SENSOR_B | EVENTO_SENSOR_C,
                            pdTRUE,     // limpa bits ao sair
                            pdTRUE,     // espera todos os bits (AND)
                            portMAX_DELAY);

        if ((bitsRecebidos & (EVENTO_SENSOR_A | EVENTO_SENSOR_B | EVENTO_SENSOR_C)) ==
            (EVENTO_SENSOR_A | EVENTO_SENSOR_B | EVENTO_SENSOR_C))
        {
            printf("  [Central] Todos sensores prontos! Processando dados...\n\n");
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}

/* =======================================================================
 * Hooks obrigatórios (mínimos para POSIX)
 * ======================================================================= */
void vApplicationMallocFailedHook(void)
{
    printf("ERRO: malloc falhou!\n");
    fflush(stdout);
    taskDISABLE_INTERRUPTS();
    for(;;);
}

void vAssertCalled(const char * const pcFileName, unsigned long ulLine)
{
    printf("ASSERT falhou em %s:%lu\n", pcFileName, ulLine);
    fflush(stdout);
    taskDISABLE_INTERRUPTS();
    for(;;);
}

void vApplicationTickHook(void) { }
void vApplicationIdleHook(void) { usleep(1000); }

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer,
                                    StackType_t **ppxIdleTaskStackBuffer,
                                    uint32_t *pulIdleTaskStackSize )
{
    static StaticTask_t xIdleTaskTCB;
    static StackType_t uxIdleTaskStack[configMINIMAL_STACK_SIZE];
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;
    *ppxIdleTaskStackBuffer = uxIdleTaskStack;
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

void vApplicationGetTimerTaskMemory( StaticTask_t **ppxTimerTaskTCBBuffer,
                                     StackType_t **ppxTimerTaskStackBuffer,
                                     uint32_t *pulTimerTaskStackSize )
{
    static StaticTask_t xTimerTaskTCB;
    static StackType_t uxTimerTaskStack[configTIMER_TASK_STACK_DEPTH];
    *ppxTimerTaskTCBBuffer = &xTimerTaskTCB;
    *ppxTimerTaskStackBuffer = uxTimerTaskStack;
    *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
}

void vApplicationDaemonTaskStartupHook(void) { }

/* =======================================================================
 * Ponto de entrada
 * ======================================================================= */
int main(void)
{
    printf("=== FreeRTOS: Exemplo 08 – Event Groups ===\n");

    /* Cria o Event Group */
    xEventos = xEventGroupCreate();

    if (xEventos == NULL)
    {
        printf("Falha ao criar o Event Group!\n");
        return -1;
    }

    /* Cria as tasks dos sensores e da central */
    xTaskCreate(vTaskSensorA, "SensorA", 1024, NULL, 1, NULL);
    xTaskCreate(vTaskSensorB, "SensorB", 1024, NULL, 1, NULL);
    xTaskCreate(vTaskSensorC, "SensorC", 1024, NULL, 1, NULL);
    xTaskCreate(vTaskCentral, "Central", 1024, NULL, 2, NULL);

    /* Inicia o escalonador */
    vTaskStartScheduler();

    for (;;);
}
