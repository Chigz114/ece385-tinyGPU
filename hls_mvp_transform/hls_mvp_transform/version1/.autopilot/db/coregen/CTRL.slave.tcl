dict set slaves CTRL {ports {vec_in {type i_ap_memory width 32} vec_out {type o_ap_memory width 32} mat {type i_ap_memory width 32} ap_start {type ap_ctrl width 1} ap_done {type ap_ctrl width 1} ap_ready {type ap_ctrl width 1} ap_idle {type ap_ctrl width 1}} mems {vec_in {width 32} vec_out {width 32} mat {width 32}} has_ctrl 1}
set datawidth 32
set addrwidth 64
set intr_clr_mode TOW
