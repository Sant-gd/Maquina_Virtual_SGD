#include <stdio.h>
#include <stdlib.h>

#define TAM_MEMORIA 1000
#define FIN_CARGA 99999
#define MIN_PALABRA -99999
#define MAX_PALABRA 99999

int main() {

    int memory[TAM_MEMORIA] = {0};
    int instruccion;
    int contador = 0;

    int accumulator = 0;
    int instructionCounter = 0;
    int instructionRegister = 0;
    int operationCode = 0;
    int operand = 0;

    int ejecutando = 1;
    int errorArchivo = 0;

    FILE *archivo;

    printf("** ¡Bienvenido a Simpletron!\t\t\t***\n");
    printf("** Introduzca su programa una instruccion\t***\n");
    printf("** (o palabra de datos) a la vez en la linea\t***\n");
    printf("** de texto de entrada. Yo indicare el numero\t***\n");
    printf("** de posicion y una interrogacion (?). Usted\t***\n");
    printf("** tecleara entonces la palabra para esa\t***\n");
    printf("** posicion. Escriba 99999 para dejar de\t***\n");
    printf("** introducir su programa.\t\t\t***\n\n");

    archivo = fopen("programa.simp", "r");

    /*
     * Carga del programa desde archivo.
     */
    if (archivo != NULL) {

        printf("** Archivo programa.simp encontrado.\t\t***\n");
        printf("** Cargando programa desde archivo...\t\t***\n\n");

        while (contador < TAM_MEMORIA) {

            int resultadoLectura = fscanf(archivo, "%d", &instruccion);

            /*
             * Se llegó correctamente al final del archivo.
             */
            if (resultadoLectura == EOF) {
                break;
            }

            /*
             * fscanf no pudo interpretar el contenido como entero.
             */
            if (resultadoLectura != 1) {
                printf("\n*** Error: el archivo contiene un dato invalido ***\n");
                printf("*** La carga del programa se cancelo ***\n");
                errorArchivo = 1;
                break;
            }

            /*
             * Valor utilizado para terminar la carga.
             */
            if (instruccion == FIN_CARGA) {
                break;
            }

            /*
             * Cada palabra de Simpletron debe tener como máximo
             * cinco dígitos, además de su signo.
             */
            if (instruccion < MIN_PALABRA ||
                instruccion > MAX_PALABRA) {

                printf("\n*** Error: palabra invalida en archivo ***\n");
                printf("*** Posicion: %03d | Valor: %d ***\n",
                       contador, instruccion);
                printf("*** Debe estar entre -99999 y +99999 ***\n");
                printf("*** La carga del programa se cancelo ***\n");

                errorArchivo = 1;
                break;
            }

            memory[contador] = instruccion;

            printf("%03d ? %+06d\n",
                   contador,
                   memory[contador]);

            contador++;
        }

        /*
         * Si se llenaron las 1000 posiciones, se verifica que
         * el archivo no contenga más instrucciones.
         */
        if (contador == TAM_MEMORIA && errorArchivo == 0) {

            if (fscanf(archivo, "%d", &instruccion) == 1 &&
                instruccion != FIN_CARGA) {

                printf("\n*** Error: memoria llena ***\n");
                printf("*** El archivo contiene mas de 1000 palabras ***\n");
                printf("*** La carga del programa se cancelo ***\n");

                errorArchivo = 1;
            }
        }

        fclose(archivo);

    } else {

        /*
         * Carga interactiva cuando programa.simp no existe.
         */
        printf("** No se encontro programa.simp.\t\t***\n");
        printf("** Se usara carga interactiva.\t\t\t***\n\n");

        while (contador < TAM_MEMORIA) {

            printf("%03d ? ", contador);

            if (scanf("%d", &instruccion) != 1) {

                printf("\n*** Error: debe introducir un numero entero ***\n");

                /*
                 * Limpia los caracteres inválidos del teclado.
                 */
                int caracter;

                while ((caracter = getchar()) != '\n' &&
                       caracter != EOF) {
                    /*
                     * No se requiere ninguna operación aquí.
                     */
                }

                continue;
            }

            if (instruccion == FIN_CARGA) {
                break;
            }

            if (instruccion < MIN_PALABRA ||
                instruccion > MAX_PALABRA) {

                printf("\n*** Error: palabra invalida ***\n");
                printf("*** Debe estar entre -99999 y +99999 ***\n");

                continue;
            }

            memory[contador] = instruccion;
            contador++;
        }

        if (contador == TAM_MEMORIA) {
            printf("\n*** Se ocuparon las 1000 posiciones de memoria ***\n");
        }
    }

    /*
     * No se ejecuta el programa cuando ocurrió un error
     * durante la carga desde archivo.
     */
    if (errorArchivo == 1) {
        return 1;
    }

    printf("\n** Se termino de cargar el programa\t\t***\n");
    printf("** Comienza la ejecucion del programa\t\t***\n\n");

    /*
     * Ciclo de ejecución de instrucciones.
     */
    while (ejecutando == 1) {

        /*
         * Verifica que el contador apunte a una posición válida.
         */
        if (instructionCounter < 0 ||
            instructionCounter >= TAM_MEMORIA) {

            printf("\n*** Error: contador de instruccion fuera de rango ***\n");
            printf("*** Direccion: %d ***\n", instructionCounter);
            printf("*** La ejecucion termino anormalmente ***\n");

            ejecutando = 0;
            break;
        }

        instructionRegister = memory[instructionCounter];

        /*
         * Formato de instrucción:
         *
         * OOAAA
         *
         * OO  = código de operación
         * AAA = dirección de memoria
         */
        operationCode = instructionRegister / 1000;
        operand = instructionRegister % 1000;

        /*
         * Por seguridad, se obtiene una dirección positiva.
         * Las instrucciones válidas normalmente son positivas.
         */
        if (operand < 0) {
            operand = -operand;
        }

        /*
         * Verifica que la dirección esté entre 000 y 999.
         */
        if (operand < 0 || operand >= TAM_MEMORIA) {

            printf("\n*** Error: operando fuera de rango ***\n");
            printf("*** Operando: %d ***\n", operand);
            printf("*** La ejecucion termino anormalmente ***\n");

            ejecutando = 0;
            break;
        }

        switch (operationCode) {

            /*
             * LEER
             */
            case 10:
                printf("? ");

                if (scanf("%d", &memory[operand]) != 1) {

                    printf("\n*** Error: entrada invalida ***\n");
                    printf("*** La ejecucion termino anormalmente ***\n");

                    ejecutando = 0;
                    break;
                }

                if (memory[operand] < MIN_PALABRA ||
                    memory[operand] > MAX_PALABRA) {

                    printf("\n*** Error: dato fuera del rango permitido ***\n");
                    printf("*** Debe estar entre -99999 y +99999 ***\n");
                    printf("*** La ejecucion termino anormalmente ***\n");

                    ejecutando = 0;
                    break;
                }

                instructionCounter++;
                break;

            /*
             * ESCRIBIR
             */
            case 11:
                printf("Salida: %+06d\n", memory[operand]);
                instructionCounter++;
                break;

            /*
             * CARGAR
             */
            case 20:
                accumulator = memory[operand];
                instructionCounter++;
                break;

            /*
             * ALMACENAR
             */
            case 21:
                memory[operand] = accumulator;
                instructionCounter++;
                break;

            /*
             * SUMAR
             */
            case 30:
                accumulator = accumulator + memory[operand];
                instructionCounter++;
                break;

            /*
             * RESTAR
             */
            case 31:
                accumulator = accumulator - memory[operand];
                instructionCounter++;
                break;

            /*
             * DIVIDIR
             */
            case 32:
                if (memory[operand] == 0) {

                    printf("\n*** Error: intento de division entre cero ***\n");
                    printf("*** La ejecucion de Simpletron termino anormalmente ***\n");

                    ejecutando = 0;

                } else {

                    accumulator = accumulator / memory[operand];
                    instructionCounter++;
                }
                break;

            /*
             * MULTIPLICAR
             */
            case 33:
                accumulator = accumulator * memory[operand];
                instructionCounter++;
                break;

            /*
             * RESIDUO O MODULO
             */
            case 34:
                if (memory[operand] == 0) {
                    printf("\n*** Error: intento de calcular residuo entre cero ***\n");
                    printf("*** La ejecucion de Simpletron termino anormalmente ***\n");
                    ejecutando = 0;
                } else {
                    accumulator = accumulator % memory[operand];
                    instructionCounter++;
                }
                break;

            /*
             * BIFURCAR
             */
            case 40:
                instructionCounter = operand;
                break;

            /*
             * BIFURCAR SI ES NEGATIVO
             */
            case 41:
                if (accumulator < 0) {
                    instructionCounter = operand;
                } else {
                    instructionCounter++;
                }
                break;

            /*
             * BIFURCAR SI ES CERO
             */
            case 42:
                if (accumulator == 0) {
                    instructionCounter = operand;
                } else {
                    instructionCounter++;
                }
                break;

            /*
             * ALTO
             */
            case 43:
                printf("\n*** Termino la ejecucion de Simpletron ***\n");
                ejecutando = 0;
                break;

            default:
                printf("\n*** Error: codigo de operacion invalido ***\n");
                printf("*** Codigo recibido: %02d ***\n", operationCode);
                printf("*** Posicion de memoria: %03d ***\n",
                       instructionCounter);
                printf("*** La ejecucion de Simpletron termino anormalmente ***\n");

                ejecutando = 0;
                break;
        }

        /*
         * Verificación del rango del acumulador.
         */
        if (ejecutando == 1 &&
            (accumulator < MIN_PALABRA ||
             accumulator > MAX_PALABRA)) {

            printf("\n*** Error: desbordamiento del acumulador ***\n");
            printf("*** Valor obtenido: %d ***\n", accumulator);
            printf("*** La ejecucion termino anormalmente ***\n");

            ejecutando = 0;
        }
    }

    /*
     * Vaciado de registros.
     */
    printf("\nREGISTROS:\n");
    printf("accumulator:            %+06d\n", accumulator);
    printf("instructionCounter:     %03d\n", instructionCounter);
    printf("instructionRegister:    %+06d\n", instructionRegister);
    printf("operationCode:          %02d\n", operationCode);
    printf("operand:                %03d\n", operand);

    /*
     * Vaciado de las 1000 posiciones de memoria.
     */
    printf("\nMEMORIA:\n\n");

    printf("        ");

    for (int i = 0; i < 10; i++) {
        printf("%7d ", i);
    }

    printf("\n");

    for (int i = 0; i < 100; i++) {

        printf("%03d    ", i * 10);

        for (int j = 0; j < 10; j++) {
            printf("%+07d ", memory[i * 10 + j]);
        }

        printf("\n");
    }

    return 0;
}