/*
   LAB 5-A: Creación de la plataforma hardware/software

   Descripcion: El programa muestra el valor de un contador en los leds de la placa de desarrollo

   2021
   Dpto. Electrónica y Electromagnetismo (Univ. Sevilla)
*/
//////////////////////////////////////////////////////////////////////////////////

#include "xparameters.h" // Contiene los parametros del hardware
#include "xgpio.h"       // Contiene los drivers del GPIO
#include "xtmrctr.h"      // Contiene los drivers del TIMER
// NOTA: los ficheros de cabecera estan en ...\LAB4.sdk\standalone_bsp_0\microblaze_0\include\

XTmrCtr timer; // Se define el puntero al timer
XStatus Status;  // variable de estado
XGpio leds;      // Se define el puntero al dispositivo GPIO de los leds


//////////////////////////////////////////////////////////////////////////////////
//
//   PROGRAMA PRINCIPAL
//
//////////////////////////////////////////////////////////////////////////////////
int main (void) {
   int contador = 0; // variable que contiene la cuenta
   int j;
   int valor1, valor2;

   // Se inicializa el puntero al dispositivo GPIO de los leds
   Status = XGpio_Initialize(&leds,XPAR_LEDS_GPIO_DEVICE_ID);
   if (Status != XST_SUCCESS) xil_printf ("GPIO ERROR: error de inicializacion de los leds\n\r");
   // NOTA: La funcion xil_printf ocupa menos memoria que las funciones printf o print.

   // Se establecen los puertos de salida del GPIO de los leds
   XGpio_SetDataDirection(&leds, 1, 0x00000000);

   // Configuracion del timer
   xil_printf("*** Configuracion del timer ...\n\r");

   // Se inicializa el puntero al timer
   Status = XTmrCtr_Initialize(&timer,XPAR_AXI_TIMER_0_DEVICE_ID);
   if (Status != XST_SUCCESS) xil_printf ("TIMER ERROR: error de inicializacion del timer\n\r");

   // Disparar el Timer con autorecarga, IT, conteo descendente
   XTmrCtr_SetOptions(&timer, 0,XTC_AUTO_RELOAD_OPTION);

   // Se define el valor de reset
   XTmrCtr_SetResetValue(&timer,0,0);

   // Iniciar la cuenta del Timer
   XTmrCtr_Start(&timer,0);

//////////////////////////////////////////////////////////////////////////////////
//
//   CUERPO DEL PROGRAMA
//
//////////////////////////////////////////////////////////////////////////////////

   xil_printf("***** Inicio del programa\r\n");

   contador=0;

   // Bucle del programa principal
   while(1){

	XGpio_DiscreteWrite(&leds, 1,contador); // se escribe en el GPIO de los leds
	for (j=1; j<100000; j++);             // tiempo de espera (NOTA: Compilar con la opción NO OPTIMIZE)
	xil_printf("*contador = %d\r\n",contador);

    if (contador < 256) contador++; // actualizacion del contador
	else contador=0;

   }
}
