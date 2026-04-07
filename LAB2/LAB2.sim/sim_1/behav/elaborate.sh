#!/bin/bash -f
xv_path="/opt/AMD/Vivado/2016.4"
ExecStep()
{
"$@"
RETVAL=$?
if [ $RETVAL -ne 0 ]
then
exit $RETVAL
fi
}
ExecStep $xv_path/bin/xelab -wto 080f25b8c6cf4bce9ab145c413c6534a -m64 --debug typical --relax --mt 8 -L xbip_utils_v3_0_7 -L c_reg_fd_v12_0_3 -L xbip_dsp48_wrapper_v3_0_4 -L xbip_pipe_v3_0_3 -L xbip_dsp48_addsub_v3_0_3 -L xbip_addsub_v3_0_3 -L c_addsub_v12_0_10 -L xil_defaultlib -L util_reduced_logic_v2_0 -L util_vector_logic_v2_0 -L unisims_ver -L unimacro_ver -L secureip -L xpm --snapshot Sim_LAB2_behav xil_defaultlib.Sim_LAB2 xil_defaultlib.glbl -log elaborate.log
