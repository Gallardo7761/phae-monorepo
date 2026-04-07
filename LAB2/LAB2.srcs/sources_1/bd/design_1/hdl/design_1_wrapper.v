//Copyright 1986-2016 Xilinx, Inc. All Rights Reserved.
//--------------------------------------------------------------------------------
//Tool Version: Vivado v.2016.4 (lin64) Build 1756540 Mon Jan 23 19:11:19 MST 2017
//Date        : Tue Apr  7 12:34:57 2026
//Host        : odin running 64-bit Arch Linux
//Command     : generate_target design_1_wrapper.bd
//Design      : design_1_wrapper
//Purpose     : IP block netlist
//--------------------------------------------------------------------------------
`timescale 1 ps / 1 ps

module design_1_wrapper
   (A,
    ADD,
    B,
    CLK,
    S,
    SCLR,
    Zero);
  input [3:0]A;
  input ADD;
  input [3:0]B;
  input CLK;
  output [3:0]S;
  input SCLR;
  output [0:0]Zero;

  wire [3:0]A;
  wire ADD;
  wire [3:0]B;
  wire CLK;
  wire [3:0]S;
  wire SCLR;
  wire [0:0]Zero;

  design_1 design_1_i
       (.A(A),
        .ADD(ADD),
        .B(B),
        .CLK(CLK),
        .S(S),
        .SCLR(SCLR),
        .Zero(Zero));
endmodule
