/*--
------------------------------------------------------------------------
--
--   LAB 2: Tutorial: uso de m?dulos IP
--
--   Descripcion: Simulacion de un sumador/restador con bit de cero
--
--   2017
--   Dpto. Electr?nica y Electromagnetismo
--   Univ. Sevilla
--
------------------------------------------------------------------------
-- */

module Sim_LAB2;

reg [3:0] A,B;
reg ADD;
reg CLK;
wire Cero;
wire [3:0] S;
reg SCLR;

integer j,k;

parameter semiperiodo=5;

design_1_wrapper UUT(.A(A),.B(B),.CLK(CLK),.Zero(Cero),.S(S),.SCLR(SCLR),.ADD(ADD));

// Test
initial begin
      
      A <= 4'b0000; 
	  B <= 4'b0000; 
      ADD <= 1;
      SCLR <= 1;
	  @(posedge CLK);
      SCLR <= 0;
	  @(posedge CLK);

         for (j=0; j<16; j=j+1) 
            for (k=0; k<16; k=k+1) begin 
			    A <= j;
                B <= k;
	            @(posedge CLK);
            end 
         
         ADD <= 0;
	     @(posedge CLK);
         for (j=0; j<16; j=j+1) 
            for (k=0; k<16; k=k+1) begin 
			    A <= j;
                B <= k;
	            @(posedge CLK);
            end 

	$stop;
end
      
// Reloj
initial begin
   CLK=0;
   forever #semiperiodo CLK=~CLK;
end

endmodule

