#include <stdio.h>
#include <unistd.h>   // usleep() no ambiente POSIX

#include "FreeRTOS.h"
#include "task.h"

/* =======================================================================
 * Exemplo 06 – Comunicação via Notificação Direta
 * Demonstra como uma task pode sinalizar outra sem usar semáforo ou fila.
 * ======================================================================= */

/* Handles das tasks */
TaskHandle_t xTaskProdutoraHandle = NULL;
TaskHandle_t xTaskConsumidoraHandle = NULL;

/* ---------- Task Produtora ---------- */
void vTaskProdutora(void *pvParameters)
{
    (void) pvParameters;

    for (;;)
    {
        printf("[Produtora] Fazendo trabalho e notificando Consumidora...\n");

        vTaskDelay(pdMS_TO_TICKS(1000));  // simula tempo de processamento

        /* Envia notificação direta para a Consumidora */
        xTaskNotifyGive(xTaskConsumidoraHandle);
    }
}

/* ---------- Task Consumidora ---------- */
void vTaskConsumidora(void *pvParameters)
{
    (void) pvParameters;

    for (;;)
    {
        /* Espera a notificação da Produtora (bloqueia indefinidamente) */
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        printf("  [Consumidora] Recebeu notificação! Executando ação...\n");

        vTaskDelay(pdMS_TO_TICKS(500));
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
    printf("=== FreeRTOS: Exemplo 06 – Notificação Direta ===\n");

    /* Cria as tasks e armazena os handles */
    xTaskCreate(vTaskConsumidora, "Consumidora", 1024, NULL, 1, &xTaskConsumidoraHandle);
    xTaskCreate(vTaskProdutora, "Produtora", 1024, NULL, 2, &xTaskProdutoraHandle);

    /* Inicia o escalonador */
    vTaskStartScheduler();

    for (;;);  // nunca deve chegar aqui
}
