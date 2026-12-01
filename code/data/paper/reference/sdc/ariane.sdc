# Adapted for post-route evaluation at the stated 28 nm corner.
# Original clock periods and I/O constraints are retained from ORFS ariane133.
set sdc_version 2.0

# Set the current design
# Design is selected by link_design in the PT run card.

set clk_name core_clock
set clk_port_name clk_i
set clk_period 3.0
set clk_io_pct 0.2

set clk_port [get_ports $clk_port_name]

create_clock -name $clk_name -period $clk_period $clk_port
set clk_io_name vclk_$clk_name
create_clock -name $clk_io_name -period $clk_period
set_clock_latency 0.535 [get_clocks $clk_name]
set_clock_latency 0.535 [get_clocks $clk_io_name]

set non_clock_inputs [remove_from_collection [all_inputs] $clk_port]

set_input_delay [expr $clk_period * $clk_io_pct] -clock $clk_io_name $non_clock_inputs
set_output_delay [expr $clk_period * $clk_io_pct] -clock $clk_io_name [all_outputs]

# Compute insertion delay through the routed core clock network.
set_propagated_clock [get_clocks core_clock]
