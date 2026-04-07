/*
 LAB 4-A: Manejo de interrupciones

 Descripcion: Se incluye un timer y un controlador de interrupciones.
 El GPIO de pulsadores genera interrupciones

 2016
 IMSE (CSIC/Univ. Sevilla)
 */
//////////////////////////////////////////////////////////////////////////////////
#include "xbasic_types.h" // Contiene tipo de datos especificos
#include "xparameters.h" // Contiene los parametros del hardware
#include "xgpio.h"       // Contiene los drivers del GPIO
#include "xtmrctr.h"      // Contiene los drivers del TIMER
#include "xintc.h"        // Contiene los drivers del CONTROLADOR DE INTERRUPCIONES
// NOTA: los ficheros de cabecera estan en ...\SDK\Workspace\standalone_bsp_0\microblaze_0\include
//////////////////////////////////////////////////////////////////////////////////

// Definicion de variables
XStatus Status;  // variable de estado
XGpio leds;      // Se define el puntero al dispositivo GPIO de los leds
XGpio btns;      // Se define el puntero al dispositivo GPIO de los conmutadores
XGpio switches;   // Se define el puntero al dispositivo GPIO de los pulsadores
XIntc intctrl;    // Se define el puntero al controlador de interrupciones
XTmrCtr ledtimer; // Se define el puntero al timer
// NOTA: XStatus, XGpio, XIntc y XTmrCtr están definidos en "xstatus.h" que se incluye
// en "xgpio.h", "xtmrctr.h" y "xintc.h"

// Definition de Constantes
#define TIMER_RESET_VALUE 50000000  // Base de conteo del Timer
Xuint32 INTRMASK = 0xFFFFFFFF;        // Mascara de interrupciones del GPIO

// Definiciones de variables
Xuint32 botones;      // variable que contiene el valor de los pulsadores
Xuint32 conmutadores = 0; // variable que contiene el valor de los conmutadores
Xuint32 switches_value;

//Prototipos de funciones de interrupción
void timer_Intr_Handler(void * CallBackRef, u8 TmrCtrNumber); // rutina de interrupcion del timer
void btns_Intr_Handler(void * CallBackRef, u8 BtnsCtrNumber); // rutina de interrupcion de los pulsadores
void switches_Intr_Handler(void * CallBackRef, u8 SwitchesCtrNumber);

// Bandera para saber que se entra en la rutina de interrupcion
static unsigned int intflag_timer = 0;

//////////////////////////////////////////////////////////////////////////////////
//
//   RUTINAS DE INTERRUPCIONES
//
//////////////////////////////////////////////////////////////////////////////////

// Rutina de interrupcion de los pulsadores
void btns_Intr_Handler(void * CallBackRef, u8 BtnsCtrNumber) {

	botones = XGpio_DiscreteRead(&btns, 1);
	xil_printf("INTERRUPCION botones=%d ...\n\r", botones);
	// Se limpia la interrupcion
	XGpio_InterruptClear(&btns, INTRMASK);
	return;
}

// Rutina de interrupcion del timer
void timer_Intr_Handler(void * CallBackRef, u8 TmrCtrNumber) {

	Xuint32 csr_temp;

	// Limpiar bandera de la interrupcion
	intflag_timer = 0;

	// Limpiar solicitud de interrupcion del Timer
	csr_temp = XTmrCtr_GetOptions(&ledtimer, 0);
	XTmrCtr_SetOptions(&ledtimer, 0, csr_temp);

	// Iniciar la cuenta del Timer
	XTmrCtr_Start(&ledtimer, 0);

	return;

} // FIN de timer_Intr_Handler

void switches_Intr_Handler(void * CallBackRef, u8 SwitchesCtrNumber) {
	switches_value = XGpio_DiscreteRead(&switches, INTRMASK);
	xil_printf("INTERRUPCION switches=%d ...\n\r", botones);
	// Se limpia la interrupcion
	XGpio_InterruptClear(&switches, INTRMASK);
	return;
}

//////////////////////////////////////////////////////////////////////////////////
//
//   PROGRAMA PRINCIPAL
//
//////////////////////////////////////////////////////////////////////////////////
int main(void) {
	Xuint32 contador = 0; // variable que contiene la cuenta
	int j;
	int estado = 0;

//////////////////////////////////////////////////////////////////////////////////
//
//   INICIALIZACION
//
//////////////////////////////////////////////////////////////////////////////////

	// Se inicializa el puntero al dispositivo GPIO de los leds
	Status = XGpio_Initialize(&leds, XPAR_LEDS_GPIO_DEVICE_ID);
	if (Status != XST_SUCCESS)
		xil_printf("GPIO ERROR: error de inicializacion de los leds\n\r");
	// NOTA: La funcion xil_printf ocupa menos memoria que las funciones printf o print.

	// Se establecen los puertos de salida del GPIO de los leds
	XGpio_SetDataDirection(&leds, 1, 0x00000000);

	//------------------------------------------------------------------------------------------------------

	// inicializacion el gpio de los pulsadores
	Status = XGpio_Initialize(&btns, XPAR_PUSH_BUTTONS_GPIO_DEVICE_ID);
	if (Status != XST_SUCCESS)
		xil_printf("GPIO ERROR: error de inicializacion de los pulsadores\n\r");

	// Se habilitan las interrupciones de los canales del GPIO de los pulsadores
	XGpio_InterruptEnable(&btns, INTRMASK);

	// Se habilitan las interrupciones del dispositivo GPIO de los pulsadores
	XGpio_InterruptGlobalEnable(&btns);

	//------------------------------------------------------------------------------------------------------

	// inicializacion el gpio de los conmutadores
	Status = XGpio_Initialize(&switches, XPAR_SWITCHES_GPIO_DEVICE_ID);
	if (Status != XST_SUCCESS)
		xil_printf(
				"GPIO ERROR: error de inicializacion de los conmutadores\n\r");

	//------------------------------------------------------------------------------------------------------
	// Configuracion del timer
	xil_printf("*** Configuracion del timer ...\n\r");

	// Se inicializa el puntero al timer
	Status = XTmrCtr_Initialize(&ledtimer, XPAR_AXI_TIMER_0_DEVICE_ID);
	if (Status != XST_SUCCESS)
		xil_printf("TIMER ERROR: error de inicializacion del timer\n\r");

	// Definicion de la rutina de interrupcion
	XTmrCtr_SetHandler(&ledtimer, timer_Intr_Handler, &ledtimer);

	// Disparar el Timer con autorecarga, IT, conteo descendente
	XTmrCtr_SetOptions(&ledtimer, 0,
	XTC_DOWN_COUNT_OPTION |
	XTC_INT_MODE_OPTION |
	XTC_AUTO_RELOAD_OPTION);

	// Se define el valor de reset
	XTmrCtr_SetResetValue(&ledtimer, 0, TIMER_RESET_VALUE);

	//------------------------------------------------------------------------------------------------------
	// Configuracion del controlador de interrupciones
	xil_printf("Configurando el controlador de interrupciones ...\n\r");

	// Se inicializa el puntero al controlador de interrupciones
	Status = XIntc_Initialize(&intctrl, XPAR_AXI_INTC_0_DEVICE_ID);
	if (Status != XST_SUCCESS)
		xil_printf(
				"INTC ERROR: error de inicializacion del controlador de interrupiones\n\r");

	// se arrancan las interrupcion
	Status = XIntc_Start(&intctrl, XIN_REAL_MODE);
	//if (Status != XST_SUCCESS) xil_printf ("INTC ERROR: error al arrancar el controlador de interrupiones\n\r");

	// Conectando el handler del timer al controlador de interrupciones
	xil_printf("Conectando el handler al controlador de interrupciones\n\r");
	Status = XIntc_Connect(&intctrl,
			XPAR_AXI_INTC_0_AXI_TIMER_0_INTERRUPT_INTR,
			(XInterruptHandler) XTmrCtr_InterruptHandler, &ledtimer);
	if (Status != XST_SUCCESS)
		xil_printf(
				"INTC ERROR: Fallo al conectar el handler de interrupcion del timer.\n\r");

	// Se conecta la rutina de interrupcion del GPIO de los pulsadores
	Status = XIntc_Connect(&intctrl,
			XPAR_AXI_INTC_0_PUSH_BUTTONS_GPIO_IP2INTC_IRPT_INTR,
			(XInterruptHandler) btns_Intr_Handler, &btns);
	if (Status != XST_SUCCESS)
		xil_printf(
				"INTC ERROR: Fallo al conectar el handler de interrupcion del GPIO de los pulsadores\n\r");

	Status = XIntc_Connect(&intctrl,
			XPAR_AXI_INTC_0_SWITCHES_GPIO_IP2INTC_IRPT_INTR,
			(XInterruptHandler) switches_Intr_Handler, &switches);
	if (Status != XST_SUCCESS)
			xil_printf(
					"INTC ERROR: Fallo al conectar el handler de interrupcion del GPIO de los switches\n\r");

	// Habilitando la entrada de interrupción en el controlador de interrupciones
	XIntc_Enable(&intctrl,
			XPAR_AXI_INTC_0_AXI_TIMER_0_INTERRUPT_INTR); // para el timer
	XIntc_Enable(&intctrl,
			XPAR_AXI_INTC_0_PUSH_BUTTONS_GPIO_IP2INTC_IRPT_INTR); // para los pulsadores
	XIntc_Enable(&intctrl,
			XPAR_AXI_INTC_0_SWITCHES_GPIO_IP2INTC_IRPT_INTR);

	//---------------------------------------------------------------
	xil_printf("Habilitando interrupciones en microblaze\n\r");
	microblaze_enable_interrupts();

	// Iniciar la cuenta del Timer
	XTmrCtr_Start(&ledtimer, 0);

//////////////////////////////////////////////////////////////////////////////////
//
//   CUERPO DEL PROGRAMA
//
//////////////////////////////////////////////////////////////////////////////////

	xil_printf("***** Inicio del programa\r\n");

	contador = 0;

	// Bucle del programa principal
	while (1) {

		conmutadores = XGpio_DiscreteRead(&switches, 1);

		if (botones == 1)
			estado = 0;  // cuenta parada
		if (botones == 2)
			estado = 1;  // reset
		if (botones == 4 && (conmutadores & 1) == 0)
			estado = 2;  // cuenta normal arriba
		if (botones == 4 && (conmutadores & 1) == 1)
			estado = 3;  // cuenta normal abajo

		xil_printf("** Botones: %d Estado: %d\r\n", botones, estado);

		if (estado == 1)
			contador = 0;                    // reset
		else if (estado == 2) {                          // cuenta normal arriba
			if (contador < 256)
				contador++;
			else
				contador = 0;
		} else if (estado == 3) {                    // cuenta normal abajo
			if (contador == 0)
				contador = 255;
			else
				contador--;
		}

		XGpio_DiscreteWrite(&leds, 1, contador); // se escribe en el GPIO de los leds
		while (intflag_timer)
			;			// esperar una interrupcion
		intflag_timer = 1;             // Activar la bandera de interrupcion

		xil_printf("**** contador= %d\r\n", contador); // se imprime el resultado en la salida standard (ver con XMD)

	}
}
