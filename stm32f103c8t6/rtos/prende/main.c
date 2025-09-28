/* Simple LED task demo:
 *
 * The LED on PC13 is toggled every 1 second.
 */
#include <string.h>

#include "FreeRTOS.h"
#include "task.h"

#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/nvic.h>


void vApplicationStackOverflowHook(xTaskHandle *pxTask, signed portCHAR *pcTaskName);

// ... (El resto del código inicial no necesita cambios)

void vApplicationStackOverflowHook(xTaskHandle *pxTask,signed portCHAR *pcTaskName) {
    (void)pxTask;
    (void)pcTaskName;
    for(;;);
}

static void gpio_setup(void) {
    rcc_clock_setup_pll(&rcc_hse_configs[RCC_CLOCK_HSE8_72MHZ]);
    rcc_periph_clock_enable(RCC_GPIOC);
    gpio_set_mode(GPIOC,GPIO_MODE_OUTPUT_2_MHZ,GPIO_CNF_OUTPUT_PUSHPULL,GPIO13);
}

/*
 * La tarea del LED modificada.
 */
static void task1(void *args) {
    (void)args;

    for (;;) {
        // Alterna el estado del LED (encendido/apagado)
        gpio_toggle(GPIOC, GPIO13);

        // --- CAMBIO PRINCIPAL ---
        // Se reemplaza el bucle for por un retardo eficiente de FreeRTOS.
        // La tarea se "duerme" por 1000 milisegundos (1 segundo).
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

int main(void) {
    gpio_setup();
    xTaskCreate(task1,"LED",100,NULL,configMAX_PRIORITIES-1,NULL);
    vTaskStartScheduler();
    for (;;)
        ;
    return 0;
}