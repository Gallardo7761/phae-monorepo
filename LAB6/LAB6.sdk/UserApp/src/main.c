/*
   LAB 6: Desarrollo de módulos IP

   Descripcion: Control de un modulo IP que hace la suma de dos números.
   Los datos de entrada se reciben de los conmutadores y la salida se muestra en
   los leds.

   2016
   IMSE (CSIC/Univ. Sevilla)
*/
//////////////////////////////////////////////////////////////////////////////////

#include "xbasic_types.h"
#include "xparameters.h"   // Contiene los parametros del hardware
#include "xgpio.h"         // Contiene los drivers del GPIO
#include "axi_adder_multiplier.h"   // Contiene los drivers del modulo IP sumador
// NOTA: los ficheros de cabecera estan en ...\LAB5\LAB5.sdk\standalone_bsp_0\microblaze_0\include\

//////////////////////////////////////////////////////////////////////////////////
//
//   DECLARACIONES
//
//////////////////////////////////////////////////////////////////////////////////

// Declaracion de variables
XStatus Status;      // Variable de estado
XGpio leds;          // Se define el puntero al dispositivo GPIO de los leds
XGpio DIP_Switches;  // Se define el puntero al dispositivo GPIO de los conmutadores
// NOTA: XStatus y XGpio están definidos en "xstatus.h" que se incluye en "xgpio.h"

//////////////////////////////////////////////////////////////////////////////////
//
//   PROGRAMA PRINCIPAL
//
//////////////////////////////////////////////////////////////////////////////////

int main (void) {

   // Declaracion de variables

	Xuint32 A,B,S;
   int i,j;

//////////////////////////////////////////////////////////////////////////////////
//
//   INICIALIZACION
//
//////////////////////////////////////////////////////////////////////////////////

   //------------------------------------------------------------------------------------------------------
   // Se inicializa el puntero al dispositivo GPIO de los leds
   Status = XGpio_Initialize(&leds,XPAR_LEDS_GPIO_DEVICE_ID); // Nota: XPAR_LED_7SEGMENT_DEVICE_ID es un parametro definido en el fichero "xparameter.h"
   if (Status != XST_SUCCESS) xil_printf ("GPIO ERROR: error de inicializacion de los leds\n\r");

   // Se establecen los puertos de salida del GPIO de los leds
   XGpio_SetDataDirection(&leds, 1, 0x00000000);

   //------------------------------------------------------------------------------------------------------
   // Se inicializa el puntero al dispositivo GPIO de los conmutadores
   Status = XGpio_Initialize(&DIP_Switches,XPAR_SWITCHES_GPIO_DEVICE_ID); // Nota: XPAR_DIP_SWITCHES_8BIT_DEVICE_ID es un parametro definido en el fichero "xparameter.h"
   if (Status != XST_SUCCESS) xil_printf ("GPIO ERROR: error de inicializacion de los conmutadores\n\r");

//////////////////////////////////////////////////////////////////////////////////
//
//   CUERPO DEL PROGRAMA
//
//////////////////////////////////////////////////////////////////////////////////

   //  Bucle principal
   while(1){

	  // Se leen los datos de los conmutadores
	  A=XGpio_DiscreteRead(&DIP_Switches,1);
	  B=A>>4;
	  A=A&15;

      // Se opera en el IP UserASIC
	  AXI_ADDER_MULTIPLIER_mWriteReg(XPAR_AXI_ADDER_MULTIPLIER_0_S00_AXI_BASEADDR,AXI_ADDER_MULTIPLIER_S00_AXI_SLV_REG1_OFFSET,A);
	  AXI_ADDER_MULTIPLIER_mWriteReg(XPAR_AXI_ADDER_MULTIPLIER_0_S00_AXI_BASEADDR,AXI_ADDER_MULTIPLIER_S00_AXI_SLV_REG2_OFFSET,B);
	  S=AXI_ADDER_MULTIPLIER_mReadReg(XPAR_AXI_ADDER_MULTIPLIER_0_S00_AXI_BASEADDR,AXI_ADDER_MULTIPLIER_S00_AXI_SLV_REG0_OFFSET);
	  //Xil_Out32(XPAR_AXI_SUMADOR_0_S00_AXI_BASEADDR+4,A);
	  //Xil_Out32(XPAR_AXI_SUMADOR_0_S00_AXI_BASEADDR+8,B);
	  //S=Xil_In32(XPAR_AXI_SUMADOR_0_S00_AXI_BASEADDR);

	  xil_printf("A= %d ; B= %d : S= %d\n\r",A,B,S);



      // Bucle de escritura en los displays
      for (i=0; i<50; i++) {

            XGpio_DiscreteWrite(&leds, 1,S);  // Se envia un dato al GPIO (Display 0)
			for (j=1; j<10000; j++);              // tiempo de espera

		}
	}
}
