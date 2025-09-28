#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/nvic.h>
#include <libopencm3/cm3/systick.h>

/*
 * Variable global para contar los milisegundos.
 * 'volatile' es crucial porque esta variable se modifica en una interrupción
 * y se lee en el bucle principal.
 */
static volatile uint32_t millis_counter = 0;

/*
 * Esta es la función que se ejecuta con cada "tick" del sistema.
 * Es el manejador de la interrupción del SysTick.
 */
void sys_tick_handler(void) {
    // Simplemente incrementamos nuestro contador de milisegundos
    millis_counter++;
}

/*
 * Función para crear un retardo bloqueante en milisegundos.
 */
static void delay_ms(uint32_t duration) {
    const uint32_t start_time = millis_counter;
    while ((millis_counter - start_time) < duration);
}

/*
 * Configura el temporizador SysTick para que genere una interrupción
 * cada 1 milisegundo (1000 Hz).
 */
static void systick_setup(void) {
    // El reloj del sistema es de 72MHz. SysTick puede usar AHB/8 = 9MHz.
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB_DIV8);

    // Valor de recarga para una interrupción de 1ms: (9,000,000 / 1000) - 1 = 8999
    systick_set_reload(8999);

    // Habilitar la interrupción del SysTick
    systick_interrupt_enable();

    // Iniciar el contador SysTick
    systick_counter_enable();
}

/*
 * Configura el reloj del sistema y el pin del LED (PC13).
 */
static void setup(void) {
    // Configura el reloj a 72MHz (usando la función moderna de libopencm3)
    rcc_clock_setup_pll(&rcc_hse_configs[RCC_CLOCK_HSE8_72MHZ]);

    // Habilita el reloj para el puerto GPIOC
    rcc_periph_clock_enable(RCC_GPIOC);

    // Configura PC13 como salida push-pull
    gpio_set_mode(GPIOC, GPIO_MODE_OUTPUT_2_MHZ, GPIO_CNF_OUTPUT_PUSHPULL, GPIO13);
}

int main(void) {
    // Ejecuta toda la configuración inicial
    setup();
    systick_setup();

    // Bucle infinito del programa principal
    for (;;) {
        // Alterna el estado del LED (lo enciende si está apagado, y viceversa)
        gpio_toggle(GPIOC, GPIO13);

        // Espera 1000 milisegundos (1 segundo)
        delay_ms(1000);
    }

    return 0;
}