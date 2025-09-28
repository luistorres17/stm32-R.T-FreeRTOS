#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/nvic.h>
#include <libopencm3/cm3/systick.h>
#include <stdint.h>

// ---------------------- DEFINICIONES DE SYSTICK --------------------------

/* Variable global 'volátil' para el contador de milisegundos. */
static volatile uint32_t millis_counter = 0;

/* Manejador de la interrupción del SysTick, se ejecuta cada 1ms. */
void sys_tick_handler(void) {
    millis_counter++;
}

/* Función de retardo bloqueante usando el contador de milisegundos. */
static void delay_ms(uint32_t duration) {
    const uint32_t start_time = millis_counter;
    while ((millis_counter - start_time) < duration);
}

/* Configura el SysTick para generar una interrupción cada 1 milisegundo. */
static void systick_setup(void) {
    // Usar reloj AHB completo (sin dividir entre 8)
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);

    // Para 72 MHz y 1 ms:
    // Ticks = 72 MHz * 0.001 s = 72000
    systick_set_reload(72000 - 1);

    systick_interrupt_enable();  // habilita interrupción
    systick_counter_enable();    // habilita contador
}


// ---------------------- DEFINICIONES DE GPIO PARA EL DISPLAY --------------------------

#define DISP_PORT   GPIOB
#define DISP_PINS   (GPIO0 | GPIO1 | GPIO5 | GPIO6 | GPIO7 | GPIO10 | GPIO11)

#define SEG_A_PIN   (1 << 0)    // PB0
#define SEG_B_PIN   (1 << 1)    // PB1
#define SEG_C_PIN   (1 << 10)   // PB10
#define SEG_D_PIN   (1 << 11)   // PB11
#define SEG_E_PIN   (1 << 5)    // PB5
#define SEG_F_PIN   (1 << 6)    // PB6
#define SEG_G_PIN   (1 << 7)    // PB7

/* Patrones para los números del 0 al 9 (Cátodo Común) */
const uint16_t display_patterns[] = {
    SEG_A_PIN | SEG_B_PIN | SEG_C_PIN | SEG_D_PIN | SEG_E_PIN | SEG_F_PIN,             // 0
    SEG_B_PIN | SEG_C_PIN,                                                             // 1
    SEG_A_PIN | SEG_B_PIN | SEG_D_PIN | SEG_E_PIN | SEG_G_PIN,                         // 2
    SEG_A_PIN | SEG_B_PIN | SEG_C_PIN | SEG_D_PIN | SEG_G_PIN,                         // 3
    SEG_B_PIN | SEG_C_PIN | SEG_F_PIN | SEG_G_PIN,                                     // 4
    SEG_A_PIN | SEG_C_PIN | SEG_D_PIN | SEG_F_PIN | SEG_G_PIN,                         // 5
    SEG_A_PIN | SEG_C_PIN | SEG_D_PIN | SEG_E_PIN | SEG_F_PIN | SEG_G_PIN,             // 6
    SEG_A_PIN | SEG_B_PIN | SEG_C_PIN,                                                 // 7
    SEG_A_PIN | SEG_B_PIN | SEG_C_PIN | SEG_D_PIN | SEG_E_PIN | SEG_F_PIN | SEG_G_PIN, // 8
    SEG_A_PIN | SEG_B_PIN | SEG_C_PIN | SEG_D_PIN | SEG_F_PIN | SEG_G_PIN,             // 9
};

// -------------------------- MAIN ----------------------------
int main(void) {
    uint8_t count = 0;

    // 1. Configurar el reloj del sistema a 72MHz
    rcc_clock_setup_pll(&rcc_hse_configs[RCC_CLOCK_HSE8_72MHZ]);

    // 2. Habilitar reloj para el puerto del display (GPIOB)
    rcc_periph_clock_enable(RCC_GPIOB);

    // 3. Configurar pines de salida para el display
    gpio_set_mode(DISP_PORT, GPIO_MODE_OUTPUT_50_MHZ, GPIO_CNF_OUTPUT_PUSHPULL, DISP_PINS);
    gpio_clear(DISP_PORT, DISP_PINS); // Asegurarse de que el display esté apagado al inicio

    // 4. Configurar el SysTick para retardos precisos
    systick_setup();

    // Bucle infinito del programa
    while (1) {
        // Mostrar el número actual en el display
        gpio_clear(DISP_PORT, DISP_PINS); // Limpia el display anterior
        gpio_set(DISP_PORT, display_patterns[count]); // Muestra el nuevo número

        // Esperar 1 segundo (1000 milisegundos)
        delay_ms(1000);

        // Incrementar el contador
        count++;

        // Si el contador pasa de 9, reiniciarlo a 0
        if (count > 9) {
            count = 0;
        }
    }

    return 0;
}