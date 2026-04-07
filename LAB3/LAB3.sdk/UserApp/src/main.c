#include "xparameters.h" // Contiene los parametros del hardware
#include "xgpio.h"       // Contiene los drivers del GPIO

XStatus Status;  // Variable de estado
XGpio SevenSeg; // Se define el puntero al dispositivo GPIO de los catodos del display 7-segmentos
XGpio Anodos; // Se define el puntero al dispositivo GPIO de los anodos del display 7-segmentos
XGpio Switches;
XGpio Leds;

int main(void) {

	unsigned int A, B, C, D;
	unsigned int E, F, G, H;
	int contador = 0;
	int i, j;
	int dataA, dataB, dataC, dataD;
	int dataE, dataF, dataG, dataH;
	int switchValue;

	//                              0   1   2   3   4   5   6   7   8   9   A   b   C   d   E   F
	unsigned int dec27seg[17] = { 192, 249, 164, 176, 153, 146, 130, 248, 128,	152, 136, 131, 198, 161, 134, 142, 255 };

	// Este es el mensaje que se muestra en los displays 7-segmentos
	//                          H   O   L   A       E   S   t   O       E   S   t   A       E   n       L   A       F   P   G   A
	unsigned int data[37] =
			{ 137, 163, 199, 136, 255, 134, 146, 135, 163, 255, 134, 146, 135,
					136, 255, 134, 171, 255, 199, 136, 255, 142, 140, 130, 136,
					255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255 };

	unsigned int anyo2026[8] = { 255, 255, 255, 255, 164, 192, 164, 146 };

	xil_printf("***** Iniciando el programa\n\r");

	xil_printf("***** Paso 1: inicializando perifericos\n\r");

	Status = XGpio_Initialize(&SevenSeg, XPAR_CATHODES_GPIO_DEVICE_ID);
	if (Status != XST_SUCCESS)
		xil_printf(
				"GPIO ERROR: error de inicializacion de los catodos del display 7-segmentos\n\r");
	XGpio_SetDataDirection(&SevenSeg, 1, 0x00000000);

	Status = XGpio_Initialize(&Anodos, XPAR_ANODES_GPIO_DEVICE_ID);
	if (Status != XST_SUCCESS)
		xil_printf(
				"GPIO ERROR: error de inicializacion de los anodos del display 7-segmentos\n\r");
	XGpio_SetDataDirection(&Anodos, 1, 0x00000000);

	XGpio_Initialize(&Switches, XPAR_SWITCHES_DEVICE_ID);
	XGpio_Initialize(&Leds, XPAR_LEDS_DEVICE_ID);

	XGpio_SetDataDirection(&Switches, 1, 0xFFFFFFFF);
	XGpio_SetDataDirection(&Leds, 1, 0x00000000);

	xil_printf("***** Paso 2: Cuerpo del programa (aplicacion de usuario)\n\r");

	while (1) {

		switchValue = XGpio_DiscreteWrite(&Switches, 1, 0x0);

		if (switchValue) {
			A = anyo2026[0]; B = anyo2026[1]; C = anyo2026[2]; D = anyo2026[3];
			E = anyo2026[4]; F = anyo2026[5]; G = anyo2026[6]; H = anyo2026[7];
		}

		if (contador < 26)
			contador++;
		else
			contador = 0;

		XGpio_DiscreteWrite(&Leds, 1, (unsigned int)contador);

		xil_printf("contador = %d\n\r", contador);

		for (i = 0; i < 50; i++) {

			XGpio_DiscreteWrite(&SevenSeg, 1, A); // Se envia un dato al GPIO (Display 7)
			XGpio_DiscreteWrite(&Anodos, 1, dataA); // Se envia el valor de anodo al GPIO (Display 7)
			for (j = 1; j < 10000; j++)
				; // tiempo de espera (NOTA: Compilar con la opción NO OPTIMIZE)

			XGpio_DiscreteWrite(&SevenSeg, 1, B); // Se envia un dato al GPIO (Display 6)
			XGpio_DiscreteWrite(&Anodos, 1, dataB); // Se envia el valor de anodo al GPIO (Display 6)
			for (j = 1; j < 10000; j++)
				; // tiempo de espera (NOTA: Compilar con la opción NO OPTIMIZE)

			XGpio_DiscreteWrite(&SevenSeg, 1, C); // Se envia un dato al GPIO (Display 5)
			XGpio_DiscreteWrite(&Anodos, 1, dataC); // Se envia el valor de anodo al GPIO (Display 5)
			for (j = 1; j < 10000; j++)
				; // tiempo de espera (NOTA: Compilar con la opción NO OPTIMIZE)

			XGpio_DiscreteWrite(&SevenSeg, 1, D); // Se envia un dato al GPIO (Display 4)
			XGpio_DiscreteWrite(&Anodos, 1, dataD); // Se envia el valor de anodo al GPIO (Display 4)
			for (j = 1; j < 10000; j++)
				; // tiempo de espera (NOTA: Compilar con la opción NO OPTIMIZE)

			XGpio_DiscreteWrite(&SevenSeg, 1, E); // Se envia un dato al GPIO (Display 3)
			XGpio_DiscreteWrite(&Anodos, 1, dataE); // Se envia el valor de anodo al GPIO (Display 3)
			for (j = 1; j < 10000; j++)
				; // tiempo de espera (NOTA: Compilar con la opción NO OPTIMIZE)

			XGpio_DiscreteWrite(&SevenSeg, 1, F); // Se envia un dato al GPIO (Display 2)
			XGpio_DiscreteWrite(&Anodos, 1, dataF); // Se envia el valor de anodo al GPIO (Display 2)
			for (j = 1; j < 10000; j++)
				; // tiempo de espera (NOTA: Compilar con la opción NO OPTIMIZE)

			XGpio_DiscreteWrite(&SevenSeg, 1, G); // Se envia un dato al GPIO (Display 1)
			XGpio_DiscreteWrite(&Anodos, 1, dataG); // Se envia el valor de anodo al GPIO (Display 1)
			for (j = 1; j < 10000; j++)
				; // tiempo de espera (NOTA: Compilar con la opción NO OPTIMIZE)

			XGpio_DiscreteWrite(&SevenSeg, 1, H); // Se envia un dato al GPIO (Display 0)
			XGpio_DiscreteWrite(&Anodos, 1, dataH); // Se envia el valor de anodo al GPIO (Display 0)
			for (j = 1; j < 10000; j++)
				; // tiempo de espera (NOTA: Compilar con la opción NO OPTIMIZE)

		}
	}
}
