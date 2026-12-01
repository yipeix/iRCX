# Post-route STA constraints for NutShell (asic_top) at T28 typical 25C.
# Identical constraints are applied across StarRC reference, OpenRCX, and iRCX.
# Because the PLL and IO pad blackboxes are stripped from the routed netlist,
# clocks are anchored directly on the three internal clock root nets.
set sdc_version 2.0

create_clock -name clk_core -period 2.0 -waveform {0 1.0} [get_nets clk_core]
create_clock -name sys_clk -period 5.0 -waveform {0 2.5} [get_pins u0_clk_xc_donottouch/I]
create_clock -name chiplink_rx_clk -period 26.0 -waveform {0 13.0} [get_nets chiplink_rx_clk]

set_clock_groups -asynchronous -group [get_clocks clk_core] -group [get_clocks sys_clk] -group [get_clocks chiplink_rx_clk]
set_propagated_clock [all_clocks]
