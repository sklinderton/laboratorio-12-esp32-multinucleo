/*********************************************************************
 * Laboratorio #12: Procesamiento multinúcleo en el ESP32
 *
 * PARTE 5 (variante) - Task1 (carga pesada) en Core 1, creada AL FINAL
 *   para que setup() alcance a crear Task2 y Task3.
 *
 *  Task1 -> Core 1 : CARGA PESADA sin delay (ya no parpadea el LED)
 *  Task2 -> Core 1 : lee el sensor de temperatura interno cada 500 ms
 *  Task3 -> Core 0 : imprime "Sistema funcionando..." cada segundo
 *
 * El loop() de Arduino se mantiene igual que en el código base
 * (Core 1, prioridad 1) para observar también su comportamiento.
 *********************************************************************/

#define LED_PIN 2

TaskHandle_t Task1;
TaskHandle_t Task2;
TaskHandle_t Task3;

unsigned long previousTime;


void setup()
{
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);

    Serial.println();
    Serial.println("---------------------------------------");
    Serial.println(" Parte5b CambioNucleo Task1Final");
    Serial.println("---------------------------------------");

    // Task2 (Core 1, prioridad 9)
    xTaskCreatePinnedToCore(task2Func, "Task2", 10000, NULL, 9, &Task2, 1);
    delay(500);
    // Task3 (Core 0, prioridad 8)
    xTaskCreatePinnedToCore(task3Func, "Task3", 10000, NULL, 8, &Task3, 0);
    delay(500);
    // Task1 (Core 1, prioridad 10)
    xTaskCreatePinnedToCore(task1Func, "Task1", 10000, NULL, 10, &Task1, 1);
    // NOTA: Task1 se crea al final; si se creara primero en el Core 1 con
    // prioridad mayor que setup() (prioridad 1), bloquearía setup() y
    // Task2/Task3 nunca llegarían a crearse.
}


//====================================================================
// TAREA 1 - Carga pesada SIN delay (satura el núcleo donde corre)
//====================================================================
void task1Func(void * pvParameters)
{
    Serial.printf("Task1 | Core:%d | Prioridad:%d | Iniciando carga pesada (sin delay)\n",
                  xPortGetCoreID(), uxTaskPriorityGet(NULL));

    while(true)
    {
        int x=0;
        for(long i=0;i<50000000;i++)
            x++;
    }
}


//====================================================================
// TAREA 2 - Lectura del sensor de temperatura cada 500 ms
//====================================================================
void task2Func(void * pvParameters)
{
    for(;;)
    {
        float temperatura = temperatureRead();

        Serial.printf("Task2 | Core:%d | Temperatura = %.1f\n",
                      xPortGetCoreID(), temperatura);

        delay(500);
    }
}


//====================================================================
// TAREA 3 - Mensaje de estado cada segundo
//====================================================================
void task3Func(void * pvParameters)
{
    for(;;)
    {
        Serial.printf("Task3 | Core:%d | Sistema funcionando...\n",
                      xPortGetCoreID());

        delay(1000);
    }
}


//====================================================================
// LOOP PRINCIPAL DE ARDUINO (igual que en el código base)
//====================================================================
void loop()
{
    Serial.printf(
        "loop() | Core:%d | Prioridad:%d | Tiempo:%lu ms\n",
        xPortGetCoreID(),
        uxTaskPriorityGet(NULL),
        millis() - previousTime
    );

    previousTime = millis();

    delay(500);
}
