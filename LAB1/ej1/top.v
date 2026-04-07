/*--
------------------------------------------------------------------------
--
--   LAB 1b: Ejercicio 1 
--
--   Descripcion: Se muestra en los displays 7-segmentos el valor de un contador
--
--   2017
--   Dpt. Electrónica y Electromagnetismo
--   Univ. Sevilla
--
------------------------------------------------------------------------
-- */

module top(
       input clk,                  // Reloj
	   input Reset,                // Puesta a cero
	   input Cuenta,               // Control de cuenta ascendente
	   output [6:0] SSEG,          // Salidas: Catodos del display 7-segmentos
	   output DP,                  // Salidas: Catodo del led del punto del display 7-segmentos
	   output [3:0] AN             // Salidas: Anodos del display 7-segmentos
    );

wire [24:0] div_frec_out; // Salida del divisor de frecuencia
wire [3:0] Cont_out;      // Salida del contador
wire clk160ms;            // Reloj de 160 ms

contador #(25) U1(clk,Reset,Cuenta,div_frec_out);  // dividor de frecuencia
contador #(4) U2(clk160ms,Reset,Cuenta,Cont_out);  // contador de 4 bits
hex2led U3(Cont_out,SSEG);                        // codificador de binario a 7-segmentos

assign clk160ms = div_frec_out[24]; // reloj de 160 ms
assign DP = 1;                      // para apagar el punto de los display-7-segmentos
assign AN = 4'b1110;            // solo se enciende el primer display-7-segmentos

endmodule


