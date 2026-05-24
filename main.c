#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

// Definição dos botões
#define BOTAO_OHM   12
#define BOTAO_BASIC 13

// Enum para estados
typedef enum {
    MENU,
    CALCULADORA_OHM,
    CALCULADORA_BASICA
} Estado;

volatile Estado estado_atual = MENU;

// Funções da Lei de Ohm
float calcular_tensao(float I, float R) { return I * R; }
float calcular_corrente(float V, float R) { return V / R; }
float calcular_resistencia(float V, float I) { return V / I; }

// Funções da calculadora básica
float soma(float a, float b) { return a + b; }
float subtracao(float a, float b) { return a - b; }
float multiplicacao(float a, float b) { return a * b; }
float divisao(float a, float b) { return b != 0 ? a / b : 0; }

// Função simulada para exibir no display
void display_write(const char *msg) {
    ESP_LOGI("DISPLAY", "%s", msg);
}

void mostrar_menu() {
    display_write("Selecione o modo:");
    display_write("C: Lei de Ohm");
    display_write("/: Calculadora Basica");
}

// Função de interrupção
static void IRAM_ATTR gpio_isr_handler(void* arg) {
    int pin = (int) arg;

    if (pin == BOTAO_OHM) {
        estado_atual = CALCULADORA_OHM;
    } else if (pin == BOTAO_BASIC) {
        estado_atual = CALCULADORA_BASICA;
    }
}

// Configuração dos GPIOs com interrupção
void setup_gpio(int pin) {
    gpio_reset_pin(pin);
    gpio_set_direction(pin, GPIO_MODE_INPUT);
    gpio_set_pull_mode(pin, GPIO_PULLUP_ONLY);
    gpio_set_intr_type(pin, GPIO_INTR_NEGEDGE);
}

void app_main() {
    setup_gpio(BOTAO_OHM);
    setup_gpio(BOTAO_BASIC);

    gpio_install_isr_service(0);
    gpio_isr_handler_add(BOTAO_OHM, gpio_isr_handler, (void*) BOTAO_OHM);
    gpio_isr_handler_add(BOTAO_BASIC, gpio_isr_handler, (void*) BOTAO_BASIC);

    mostrar_menu();

    while (true) {
        switch (estado_atual) {
            case MENU:
                // Apenas mostra menu
                break;

            case CALCULADORA_OHM: {
                display_write("Modo: Lei de Ohm");
                float V = calcular_tensao(2.0, 10.0);
                char buffer[64];
                sprintf(buffer, "V=%.2f V", V);
                display_write(buffer);
                estado_atual = MENU; // volta para menu
                break;
            }

            case CALCULADORA_BASICA: {
                display_write("Modo: Calculadora Basica");
                float resultado = soma(5.0, 3.0);
                char buffer[64];
                sprintf(buffer, "5+3=%.2f", resultado);
                display_write(buffer);
                estado_atual = MENU; // volta para menu
                break;
            }
        }

        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}
