`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 09.04.2026 10:53:31
// Design Name: 
// Module Name: adder_multiplier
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


module adder_multiplier(
    input [3:0] A, B,
    input sel,
    output reg [7:0] R 
);

always @(*) begin
    case(sel)
        1'b0: R <= A + B;
        1'b1: R <= A * B;
        default: R <= 8'b0;
    endcase
end

endmodule
