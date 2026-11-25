/*********************************************************************
 * Laboratorio: Uso de los dos núcleos del ESP32 con FreeRTOS
 *
 * PARTE 2 - Modificando velocidades:
 *   Task1 200 -> 100 ms | Task2 600 -> 1000 ms | Task3 100 -> 50 ms
 *
 * Curso: Interacción Persona-Máquina
 *
 * Objetivo:
 * Aprender a crear tareas independientes utilizando FreeRTOS y
 * asignarlas a un núcleo específico del ESP32.
 *
 * En este ejemplo se crean tres tareas:
 *
 *  Task1 -> Core 0
 *  Task2 -> Core 1
 *  Task3 -> Core 0
 *
 * Además, el loop() de Arduino continúa ejecutándose como una tarea
 * adicional administrada por FreeRTOS.
 *********************************************************************/


//====================================================================
// Variables para almacenar los identificadores (handles) de las tareas
//====================================================================
TaskHandle_t Task1;
TaskHandle_t Task2;
TaskHandle_t Task3;


//====================================================================
// Variables para medir el tiempo entre ejecuciones
//====================================================================
unsigned long previousTime;
unsigned long previousTime1;
unsigned long previousTime2;
unsigned long previousTime3;


//====================================================================
// SETUP
//====================================================================
void setup()
{
    Serial.begin(115200);

    Serial.println();
    Serial.println("---------------------------------------");
    Serial.println(" Laboratorio de Multitarea con ESP32");
    Serial.println("---------------------------------------");


    //--------------------------------------------------------------
    // Crear la Tarea 1
    //--------------------------------------------------------------
    xTaskCreatePinnedToCore(

        task1Func,             // Función que ejecutará la tarea

        "Task1",               // Nombre de la tarea

        10000,                 // Tamaño de la pila (Stack)

        NULL,                  // Parámetros enviados a la tarea

        10,                    // Prioridad (0 = menor prioridad)

        &Task1,                // Variable donde se almacena el Handle

        0                      // Núcleo donde se ejecutará (Core 0)

    );

    delay(500);


    //--------------------------------------------------------------
    // Crear la Tarea 2
    //--------------------------------------------------------------
    xTaskCreatePinnedToCore(

        task2Func,

        "Task2",

        10000,

        NULL,

        9,

        &Task2,

        1                      // Core 1

    );

    delay(500);


    //--------------------------------------------------------------
    // Crear la Tarea 3
    //--------------------------------------------------------------
    xTaskCreatePinnedToCore(

        task3Func,

        "Task3",

        10000,

        NULL,

        8,

        &Task3,

        0                      // Core 0

    );
}


//====================================================================
// TAREA 1
//====================================================================
void task1Func(void * pvParameters)
{
    for(;;)
    {
        Serial.printf(
            "Task1 | Core:%d | Prioridad:%d | Tiempo:%lu ms\n",
            xPortGetCoreID(),              // Núcleo actual
            uxTaskPriorityGet(NULL),       // Prioridad
            millis() - previousTime1       // Tiempo desde la última ejecución
        );

        previousTime1 = millis();

        // Esperar 200 ms antes de volver a ejecutarse.
        // También podría utilizarse:
        //
        // vTaskDelay(pdMS_TO_TICKS(200));
        //
        delay(100);    // Parte 2: 200 ms -> 100 ms
    }
}


//====================================================================
// TAREA 2
//====================================================================
void task2Func(void * pvParameters)
{
    for(;;)
    {
        Serial.printf(
            "Task2 | Core:%d | Prioridad:%d | Tiempo:%lu ms\n",
            xPortGetCoreID(),
            uxTaskPriorityGet(NULL),
            millis() - previousTime2
        );

        previousTime2 = millis();

        delay(1000);   // Parte 2: 600 ms -> 1000 ms
    }
}


//====================================================================
// TAREA 3
//====================================================================
void task3Func(void * pvParameters)
{
    for(;;)
    {
        Serial.printf(
            "Task3 | Core:%d | Prioridad:%d | Tiempo:%lu ms\n",
            xPortGetCoreID(),
            uxTaskPriorityGet(NULL),
            millis() - previousTime3
        );

        previousTime3 = millis();

        delay(50);     // Parte 2: 100 ms -> 50 ms
    }
}


//====================================================================
// LOOP PRINCIPAL DE ARDUINO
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
