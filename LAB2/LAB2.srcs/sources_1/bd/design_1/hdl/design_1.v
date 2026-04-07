//Copyright 1986-2016 Xilinx, Inc. All Rights Reserved.
//--------------------------------------------------------------------------------
//Tool Version: Vivado v.2016.4 (lin64) Build 1756540 Mon Jan 23 19:11:19 MST 2017
//Date        : Tue Apr  7 12:34:57 2026
//Host        : odin running 64-bit Arch Linux
//Command     : generate_target design_1.bd
//Design      : design_1
//Purpose     : IP block netlist
//--------------------------------------------------------------------------------
`timescale 1 ps / 1 ps

(* CORE_GENERATION_INFO = "design_1,IP_Integrator,{x_ipVendor=xilinx.com,x_ipLibrary=BlockDiagram,x_ipName=design_1,x_ipVersion=1.00.a,x_ipLanguage=VERILOG,numBlks=3,numReposBlks=3,numNonXlnxBlks=0,numHierBlks=0,maxHierDepth=0,numSysgenBlks=0,numHlsBlks=0,numHdlrefBlks=0,numPkgbdBlks=0,bdsource=USER,synth_mode=OOC_per_IP}" *) (* HW_HANDOFF = "design_1.hwdef" *) 
module design_1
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

  wire ADD_1;
  wire [3:0]A_1;
  wire [3:0]B_1;
  wire CLK_1;
  wire SCLR_1;
  wire [3:0]c_addsub_0_S;
  wire util_reduced_logic_0_Res;
  wire [0:0]util_vector_logic_0_Res;

  assign ADD_1 = ADD;
  assign A_1 = A[3:0];
  assign B_1 = B[3:0];
  assign CLK_1 = CLK;
  assign S[3:0] = c_addsub_0_S;
  assign SCLR_1 = SCLR;
  assign Zero[0] = util_vector_logic_0_Res;
  design_1_c_addsub_0_0 c_addsub_0
       (.A(A_1),
        .ADD(ADD_1),
        .B(B_1),
        .CLK(CLK_1),
        .S(c_addsub_0_S),
        .SCLR(SCLR_1));
  design_1_util_reduced_logic_0_0 util_reduced_logic_0
       (.Op1(c_addsub_0_S),
        .Res(util_reduced_logic_0_Res));
  design_1_util_vector_logic_0_0 util_vector_logic_0
       (.Op1(util_reduced_logic_0_Res),
        .Res(util_vector_logic_0_Res));
endmodule
