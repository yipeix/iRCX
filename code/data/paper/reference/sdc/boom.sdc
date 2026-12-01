# Post-route STA constraints for BOOM (asic_top) at T28 typical 25C.
# Identical constraints are applied across StarRC reference, OpenRCX, and iRCX.
# Follows the same single-clock + virtual I/O clock structure as ariane.sdc.
set sdc_version 2.0

set clk_name core_clock
set clk_port_name clock
set clk_period 2.0
set clk_io_pct 0.2

set clk_port [get_ports $clk_port_name]
create_clock -name $clk_name -period $clk_period -waveform {0 1.0} $clk_port

set clk_io_name vclk_$clk_name
create_clock -name $clk_io_name -period $clk_period -waveform {0 1.0}

set non_clock_inputs [remove_from_collection [all_inputs] $clk_port]
set_input_delay [expr {$clk_period * $clk_io_pct}] -clock $clk_io_name $non_clock_inputs
set_output_delay [expr {$clk_period * $clk_io_pct}] -clock $clk_io_name [all_outputs]

set_propagated_clock [get_clocks $clk_name]
