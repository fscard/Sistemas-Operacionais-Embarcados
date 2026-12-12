#include <stdio.h>
#include <unistd.h>   // para usleep() no port POSIX

#include "FreeRTOS.h"
#include "task.h"

/* =======================================================================
 * Exemplo 07 – Notificação Direta com Valor
 * Demonstra como uma task envia diferentes códigos de evento para outra.
 * ======================================================================= */

/* Handles das tasks */
TaskHandle_t xTaskProdutoraHandle = NULL;
TaskHandle_t xTaskConsumidoraHandle = NULL;

/* Códigos de evento */
#define EVENTO_SENSOR   1
#define EVENTO_ERRO     2
#define EVENTO_RESET    3

/* ---------- Task Produtora ---------- */
void vTaskProdutora(void *pvParameters)
{
    (void) pvParameters;
    int contador = 0;

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(1000)); // simula tempo de coleta

        contador++;

        /* Envia diferentes eventos para a consumidora */
        uint32_t evento;

        if (contador % 5 == 0)
            evento = EVENTO_RESET;
        else if (contador % 3 == 0)
            evento = EVENTO_ERRO;
        else
            evento = EVENTO_SENSOR;

        printf("[Produtora] Gerando evento: %u\n", evento);

        /* Envia valor diretamente para a task consumidora */
        xTaskNotify(xTaskConsumidoraHandle,
                    evento,
                    eSetValueWithOverwrite);
    }
}

/* ---------- Task Consumidora ---------- */
void vTaskConsumidora(void *pvParameters)
{
    (void) pvParameters;
    uint32_t valorRecebido = 0;

    for (;;)
    {
        /* Espera uma notificação com valor */
        xTaskNotifyWait(0,           // bits de entrada (não filtramos)
                        0,           // bits a limpar ao sair
                        &valorRecebido, // saída: valor recebido
                        portMAX_DELAY);

        /* Trata o evento conforme o valor recebido */
        switch (valorRecebido)
        {
            case EVENTO_SENSOR:
                printf("  [Consumidora] Leitura de sensor recebida!\n");
                break;

            case EVENTO_ERRO:
                printf("  [Consumidora] Evento de ERRO detectado!\n");
                break;

            case EVENTO_RESET:
                printf("  [Consumidora] Evento de RESET solicitado!\n");
                break;

            default:
                printf("  [Consumidora] Evento desconhecido: %lu\n", valorRecebido);
                break;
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
    printf("=== FreeRTOS: Exemplo 07 – Notificação Direta com Valor ===\n");

    /* Cria as tasks e armazena os handles */
    xTaskCreate(vTaskConsumidora, "Consumidora", 1024, NULL, 1, &xTaskConsumidoraHandle);
    xTaskCreate(vTaskProdutora, "Produtora", 1024, NULL, 2, &xTaskProdutoraHandle);

    vTaskStartScheduler();

    for (;;);
}
