# 
# Usage: To re-create this platform project launch xsct with below options.
# xsct D:\Xilinx\Projects\ece385_final_project_v2\TopLevel\platform.tcl
# 
# OR launch xsct and run below command.
# source D:\Xilinx\Projects\ece385_final_project_v2\TopLevel\platform.tcl
# 
# To create the platform in a different location, modify the -out option of "platform create" command.
# -out option specifies the output directory of the platform project.

platform create -name {TopLevel}\
-hw {D:\Xilinx\Projects\ece385_final_project_v2\TopLevel.xsa}\
-out {D:/Xilinx/Projects/ece385_final_project_v2}

platform write
domain create -name {standalone_microblaze_0} -display-name {standalone_microblaze_0} -os {standalone} -proc {microblaze_0} -runtime {cpp} -arch {32-bit} -support-app {dhrystone}
platform generate -domains 
platform active {TopLevel}
platform generate -quick
platform generate
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform clean
platform generate
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform clean
platform generate
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform clean
platform generate
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform clean
platform generate
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project/renderer_top.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform clean
platform generate
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/TopLevel.xsa}
platform generate -domains 
bsp reload
catch {bsp regenerate}
platform generate -domains standalone_microblaze_0 
catch {bsp regenerate}
platform clean
platform generate
platform clean
platform generate
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
bsp reload
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform clean
platform generate
platform clean
platform generate
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
platform active {TopLevel}
platform config -updatehw {D:/Xilinx/Projects/ece385_final_project_v2/TopLevel.xsa}
platform generate -domains 
