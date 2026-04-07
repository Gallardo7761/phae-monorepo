/*--
------------------------------------------------------------------------
--
--   LAB 1a: Tutorial - Vivado en modo proyecto
--
--   Descripcion: Se describe un contador ascendente
--
--   2017
--   Dpt. Electrónica y Electromagnetismo
--   Univ. Sevilla
--
------------------------------------------------------------------------
-- */

module contador #(parameter N=8) ( //Anchura del contador
       input clk,                  // Reloj
	   input Reset,                // Puesta a cero
	   input Cuenta,               // Control de cuenta ascendente
	   output [N-1:0] Dout         // Salidas
    );

reg [N-1:0] cont; // registro interno del contador

always @(posedge clk)                        // Sincronizar con flanco de subida
	    if (Reset==1) cont = 0;             // puesta a cero sincrona	
		else if (Cuenta==1) cont = cont+1;  // cuenta hacia arriba
	  
assign Dout = cont;  // Asignacion de salidas

endmodule

