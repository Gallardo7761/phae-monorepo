/*--
------------------------------------------------------------------------
--
--   LAB 1c: Ejercicio 2
--
--   Descripcion: Se coloca la ALU y se muestra el resultado en un 
--                display 7-segmentos
--
--   2017
--   Dpt. Electrónica y Electromagnetismo
--   Univ. Sevilla
--
------------------------------------------------------------------------
-- */
module top(
      input [3:0] Rin, Sin, // Entrada de datos
	  output Cout,          // Salida de acarreo
	  output Cero,          // Salida de resultado igual a cero
	  input [1:0] CONTROL,  // Entradas de control de operacion
	  output [6:0] SSEG,    // Salida de datos. Catodos del display 7-segmentos
	  output DP,            // Catodos del punto del display 7-segmentos
	  output [3:0] AN       // Salida de datos. Anodos del display 7-segmentos
    );

wire [3:0] Fout; // Salida de datos

ALU U1(Rin,Sin,Fout,Cout,Cero,CONTROL);
hex2led U2(Fout,SSEG);

assign DP = 1;          // Se apagan los puntos en lpos displays 7-segmentos
assign AN = 4'b1110; // solo se enciende el primer display 7-segmentos

endmodule

