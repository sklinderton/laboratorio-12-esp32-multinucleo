/*********************************************************************
 * Laboratorio #12 - Mini reto 2
 *
 * Cada núcleo controla un LED diferente:
 *
 *  Core 0 -> LED integrado (GPIO2) parpadea cada 100 ms
 *  Core 1 -> LED externo   (GPIO4) parpadea cada 700 ms
 *            (LED + resistencia de 220-330 ohm a GND)
 *
 * El monitor serial imprime el núcleo (xPortGetCoreID()) en cada cambio.
 *
 * A los 10 s se agrega durante 4 s una carga pesada SIN delay en el núcleo indicado
 * por CARGA_NUCLEO, con mayor prioridad que el LED de ese núcleo:
 * solo el LED de ese núcleo deja de parpadear; el otro sigue normal.
 *********************************************************************/

#define LED_CORE0      2        // LED integrado
#define LED_CORE1      4        // LED externo (azul grande)
#define CARGA_NUCLEO   0        // 0 = congela el LED GPIO2, 1 = congela el GPIO4
#define INICIO_CARGA   10000    // ms tras el arranque
#define DURACION_CARGA 4000     // ms (menos de 5 s: el watchdog del Core 0 reinicia a los 5 s)


void tareaLED(void * pv)
{
    int pin       = ((int*)pv)[0];
    int periodoMs = ((int*)pv)[1];
    bool estado = false;

    for(;;)
    {
        estado = !estado;
        digitalWrite(pin, estado);
        Serial.printf("Core %d | LED GPIO%d %s\n", xPortGetCoreID(), pin, estado ? "ON" : "OFF");
        vTaskDelay(pdMS_TO_TICKS(periodoMs));
    }
}

void tareaCarga(void * pv)
{
    vTaskDelay(pdMS_TO_TICKS(INICIO_CARGA));
    Serial.printf("Core %d | >>> CARGA PESADA INICIADA (sin delay, %d s) <<<\n",
                  xPortGetCoreID(), DURACION_CARGA / 1000);

    // Cálculo intensivo SIN delay durante DURACION_CARGA ms: mientras dura,
    // el LED de este núcleo deja de parpadear. Se limita en el tiempo porque
    // si la tarea IDLE0 no corre en 5 s, el watchdog reinicia el ESP32.
    uint32_t inicio = millis();
    volatile int x = 0;
    while (millis() - inicio < DURACION_CARGA)
    {
        for (long i = 0; i < 100000; i++) x++;
    }

    Serial.printf("Core %d | >>> CARGA TERMINADA: el LED vuelve a parpadear <<<\n", xPortGetCoreID());
    vTaskDelete(NULL);
}

int paramsCore0[2] = {LED_CORE0, 100};
int paramsCore1[2] = {LED_CORE1, 700};

void setup()
{
    Serial.begin(115200);
    pinMode(LED_CORE0, OUTPUT);
    pinMode(LED_CORE1, OUTPUT);
    delay(500);

    Serial.println();
    Serial.println("---------------------------------------");
    Serial.println(" Mini reto 2: un LED por núcleo");
    Serial.println("---------------------------------------");

    xTaskCreatePinnedToCore(tareaLED,   "LED0",  4096, paramsCore0, 2, NULL, 0);
    xTaskCreatePinnedToCore(tareaLED,   "LED1",  4096, paramsCore1, 2, NULL, 1);
    xTaskCreatePinnedToCore(tareaCarga, "Carga", 4096, NULL,        5, NULL, CARGA_NUCLEO);
}

void loop()
{
    vTaskDelete(NULL);
}
