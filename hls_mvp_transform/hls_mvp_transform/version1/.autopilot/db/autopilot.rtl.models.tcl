set SynModuleInfo {
  {SRCNAME matrix_vector_mult_Pipeline_Load_Matrix_Row_Load_Matrix_Col MODELNAME matrix_vector_mult_Pipeline_Load_Matrix_Row_Load_Matrix_Col RTLNAME matrix_vector_mult_matrix_vector_mult_Pipeline_Load_Matrix_Row_Load_Matrix_Col
    SUBMODULES {
      {MODELNAME matrix_vector_mult_flow_control_loop_pipe_sequential_init RTLNAME matrix_vector_mult_flow_control_loop_pipe_sequential_init BINDTYPE interface TYPE internal_upc_flow_control INSTNAME matrix_vector_mult_flow_control_loop_pipe_sequential_init_U}
    }
  }
  {SRCNAME matrix_vector_mult_Pipeline_Calc_Row MODELNAME matrix_vector_mult_Pipeline_Calc_Row RTLNAME matrix_vector_mult_matrix_vector_mult_Pipeline_Calc_Row
    SUBMODULES {
      {MODELNAME matrix_vector_mult_fadd_32ns_32ns_32_5_full_dsp_1 RTLNAME matrix_vector_mult_fadd_32ns_32ns_32_5_full_dsp_1 BINDTYPE op TYPE fadd IMPL fulldsp LATENCY 4 ALLOW_PRAGMA 1}
      {MODELNAME matrix_vector_mult_fmul_32ns_32ns_32_4_max_dsp_1 RTLNAME matrix_vector_mult_fmul_32ns_32ns_32_4_max_dsp_1 BINDTYPE op TYPE fmul IMPL maxdsp LATENCY 3 ALLOW_PRAGMA 1}
    }
  }
  {SRCNAME matrix_vector_mult MODELNAME matrix_vector_mult RTLNAME matrix_vector_mult IS_TOP 1
    SUBMODULES {
      {MODELNAME matrix_vector_mult_fdiv_32ns_32ns_32_16_no_dsp_1 RTLNAME matrix_vector_mult_fdiv_32ns_32ns_32_16_no_dsp_1 BINDTYPE op TYPE fdiv IMPL fabric LATENCY 15 ALLOW_PRAGMA 1}
      {MODELNAME matrix_vector_mult_fcmp_32ns_32ns_1_2_no_dsp_1 RTLNAME matrix_vector_mult_fcmp_32ns_32ns_1_2_no_dsp_1 BINDTYPE op TYPE fcmp IMPL auto LATENCY 1 ALLOW_PRAGMA 1}
      {MODELNAME matrix_vector_mult_M_RAM_1WNR_AUTO_1R1W RTLNAME matrix_vector_mult_M_RAM_1WNR_AUTO_1R1W BINDTYPE storage TYPE ram_1wnr IMPL auto LATENCY 2 ALLOW_PRAGMA 1}
      {MODELNAME matrix_vector_mult_CTRL_s_axi RTLNAME matrix_vector_mult_CTRL_s_axi BINDTYPE interface TYPE interface_s_axilite}
    }
  }
}
