/*--
------------------------------------------------------------------------
--
--   LAB 1a: Tutorial - Vivado en modo proyecto
--
--   Descripcion: Simulacion del contador
--
--   2017
--   Dpt. Electr?nica y Electromagnetismo
--   Univ. Sevilla
--
------------------------------------------------------------------------
--*/

module contador_tb;

reg CLK;
reg Reset;
reg Cuenta;
wire [7:0] Dout;
integer i;

parameter semiperiodo=10;

// Circuit Under Test
contador CUT(CLK,Reset,Cuenta,Dout);

// Generador de se?ales
initial begin
	    Reset <=0;
	    Cuenta <= 0;
		#20;
	    Reset <= 1;
		#20;
	    Reset <= 0;
		@(posedge CLK);
		@(posedge CLK);
		@(posedge CLK);
		
	    Cuenta <= 1;
		for (i=1; i<21; i=i+1) @(posedge CLK); // Cuenta durante 20 ciclos 
		
		// Fin de la simulacion
	    $stop;
end 
	  
// Generador de reloj
initial begin
  CLK=0;
  forever #semiperiodo CLK = ~CLK;
end

endmodule


	