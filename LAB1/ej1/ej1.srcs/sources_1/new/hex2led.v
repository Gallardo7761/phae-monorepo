`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 07.04.2026 11:45:17
// Design Name: 
// Module Name: hex2led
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


module hex2led(
    input [3:0] bin,
    output reg [6:0] sseg
);

always @(*) begin
    case(bin)
        4'h0: sseg = 7'b0111111; // 0
        4'h1: sseg = 7'b0000110; // 1
        4'h2: sseg = 7'b1011011; // 2
        4'h3: sseg = 7'b1001111; // 3
        4'h4: sseg = 7'b1100110; // 4
        4'h5: sseg = 7'b1101101; // 5
        4'h6: sseg = 7'b1111101; // 6
        4'h7: sseg = 7'b0000111; // 7
        4'h8: sseg = 7'b1111111; // 8
        4'h9: sseg = 7'b1101111; // 9
        4'hA: sseg = 7'b1110111; // A
        4'hB: sseg = 7'b1111100; // b
        4'hC: sseg = 7'b0111001; // C
        4'hD: sseg = 7'b1011110; // d
        4'hE: sseg = 7'b1111001; // E
        4'hF: sseg = 7'b1110001; // F
        default: sseg = 7'b0000000; // Apagado
    endcase
end

endmodule
