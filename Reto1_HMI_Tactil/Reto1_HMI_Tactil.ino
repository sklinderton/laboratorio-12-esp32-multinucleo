/*********************************************************************
 * Laboratorio #12 - Mini reto 1
 *
 * Interfaz persona-máquina con los dos núcleos:
 *
 *  Core 0 -> tareaSensor   : lee continuamente el pin táctil T0 (GPIO4)
 *                            y cuenta cada toque.
 *  Core 1 -> tareaActuador : enciende el LED integrado (GPIO2) mientras
 *                            se toca el pin y muestra el contador por Serial.
 *
 *  Carga artificial -> tareaCarga: a los 10 s arranca un cálculo intensivo
 *                      SIN delay en el Core 0 (el mismo del sensor), con
 *                      prioridad menor. El sistema sigue respondiendo porque
 *                      el planificador siempre le da el núcleo al sensor
 *                      (mayor prioridad) cuando este despierta.
 *********************************************************************/

#define LED_PIN        2
#define TOUCH_PIN      T0       // GPIO4
#define CARGA_NUCLEO   0        // Núcleo donde se agrega la carga artificial
#define INICIO_CARGA   10000    // ms tras el arranque

volatile bool     tocando  = false;
volatile uint32_t contador = 0;
volatile uint32_t lecturaActual = 0;
uint32_t umbralToque, umbralSuelta;


//====================================================================
// CORE 0 - Lectura continua del sensor táctil
//====================================================================
void tareaSensor(void * pv)
{
    for(;;)
    {
        uint32_t v = touchRead(TOUCH_PIN);
        lecturaActual = v;

        if (!tocando && v < umbralToque)        // flanco: se empezó a tocar
        {
            tocando = true;
            contador++;
        }
        else if (tocando && v > umbralSuelta)   // se soltó (con histéresis)
        {
            tocando = false;
        }

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}


//====================================================================
// CORE 1 - Control del actuador (LED) y salida por Serial
//====================================================================
void tareaActuador(void * pv)
{
    uint32_t ultimoContador = 0;

    for(;;)
    {
        digitalWrite(LED_PIN, tocando ? HIGH : LOW);

        if (contador != ultimoContador)
        {
            ultimoContador = contador;
            Serial.printf("[Core %d] Toque detectado -> Contador = %lu  (lectura %lu)\n",
                          xPortGetCoreID(), (unsigned long)ultimoContador,
                          (unsigned long)lecturaActual);
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}


//====================================================================
// Carga computacional artificial (sin delay)
//====================================================================
void tareaCarga(void * pv)
{
    vTaskDelay(pdMS_TO_TICKS(INICIO_CARGA));
    Serial.printf("[Core %d] >>> CARGA ARTIFICIAL INICIADA (sin delay) <<<\n", xPortGetCoreID());

    volatile uint32_t x = 0;
    uint32_t ultimoReporte = millis();
    uint32_t inicioBloque  = millis();

    for(;;)
    {
        for (long i = 0; i < 100000; i++) x++;       // cálculo intensivo

        // Cada 200 ms de cálculo cede 1 tick (1 ms) para que la tarea IDLE
        // del núcleo alimente al watchdog; sin esto el ESP32 se reinicia
        // (task_wdt: "Aborting"). La carga sigue ocupando >99 % del núcleo.
        if (millis() - inicioBloque >= 200)
        {
            vTaskDelay(1);
            inicioBloque = millis();
        }

        if (millis() - ultimoReporte >= 3000)
        {
            ultimoReporte = millis();
            Serial.printf("[Core %d] Carga trabajando... %lu millones de iteraciones\n",
                          xPortGetCoreID(), (unsigned long)(x / 1000000));
        }
    }
}


void setup()
{
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
    delay(500);

    // Calibración: promedio de lecturas sin tocar
    uint32_t suma = 0;
    for (int i = 0; i < 20; i++) { suma += touchRead(TOUCH_PIN); delay(10); }
    uint32_t base = suma / 20;
    umbralToque  = base * 70 / 100;
    umbralSuelta = base * 85 / 100;

    Serial.println();
    Serial.println("---------------------------------------");
    Serial.println(" Mini reto 1: HMI táctil con dos núcleos");
    Serial.println("---------------------------------------");
    Serial.printf("Base táctil = %lu | umbral toque < %lu | suelta > %lu\n",
                  (unsigned long)base, (unsigned long)umbralToque, (unsigned long)umbralSuelta);

    xTaskCreatePinnedToCore(tareaSensor,   "Sensor",   4096, NULL, 3, NULL, 0);
    xTaskCreatePinnedToCore(tareaActuador, "Actuador", 4096, NULL, 3, NULL, 1);
    xTaskCreatePinnedToCore(tareaCarga,    "Carga",    4096, NULL, 1, NULL, CARGA_NUCLEO);
}

void loop()
{
    vTaskDelete(NULL);   // el loop de Arduino no se usa
}
