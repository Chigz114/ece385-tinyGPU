############################################################
## This file is generated automatically by Vitis HLS.
## Please DO NOT edit it.
## Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
############################################################
open_project hls_mvp_transform
set_top matrix_vector_mult
add_files source/matrix_mult.cpp
open_solution "version1" -flow_target vivado
set_part {xc7s50csga324-1}
create_clock -period 12 -name default
#source "./hls_mvp_transform/version1/directives.tcl"
#csim_design
csynth_design
#cosim_design
export_design -rtl verilog -format ip_catalog
