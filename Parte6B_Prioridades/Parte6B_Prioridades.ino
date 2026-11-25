/*********************************************************************
 * Laboratorio #12: Procesamiento multinúcleo en el ESP32
 *
 * PARTE 6 - Configuración B (con delay): Task1=10, Task2=1, Task3=1
 *
 *  Task1 -> Core 0 : parpadea el LED integrado (GPIO2) cada 200 ms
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
    Serial.println(" Parte6B Prioridades");
    Serial.println("---------------------------------------");

    // Task1 (Core 0, prioridad 10)
    xTaskCreatePinnedToCore(task1Func, "Task1", 10000, NULL, 10, &Task1, 0);
    delay(500);
    // Task2 (Core 1, prioridad 1)
    xTaskCreatePinnedToCore(task2Func, "Task2", 10000, NULL, 1, &Task2, 1);
    delay(500);
    // Task3 (Core 0, prioridad 1)
    xTaskCreatePinnedToCore(task3Func, "Task3", 10000, NULL, 1, &Task3, 0);
}


//====================================================================
// TAREA 1 - Parpadeo del LED integrado cada 200 ms
//====================================================================
void task1Func(void * pvParameters)
{
    bool estado = false;

    for(;;)
    {
        estado = !estado;
        digitalWrite(LED_PIN, estado);

        Serial.printf("Task1 | Core:%d | LED %s\n",
                      xPortGetCoreID(), estado ? "ON" : "OFF");

        delay(200);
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
