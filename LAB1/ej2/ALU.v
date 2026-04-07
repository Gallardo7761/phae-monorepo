`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 25.01.2017 16:57:52
// Design Name: 
// Module Name: ALU
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: 
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////


module ALU(
            input [3:0] Rin, Sin, // Entrada de datos
            output [3:0] Fout,    // Salida de datos
            output Cout,          // Salida de acarreo
            output Cero,          // Salida de resultado igual a cero
            input [1:0] CONTROL   // Entradas de control de operacion
    );

reg [4:0] Result;
wire [4:0] A,B;

assign A = {1'b0,Rin};
assign B = {1'b0,Sin};
assign Fout = Result[3:0];
assign Cout = Result[4];
assign Cero = Result[3] | Result[2] | Result[1] | Result[0];

always @(Rin or Sin or CONTROL)
   case (CONTROL)
        0: Result = A + B;
        1: Result = A - B;
        2: Result = A | B;
        default Result = A & B;
    endcase

endmodule
