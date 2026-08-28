# Directory: sim

## Folder structure
PINAKA(ROOT)
      |
      |--rtl/
      |      +-- ip                 # IP design
      |      +-- common             # common rtl
      |      +-- top                # Top RTL
      |  
      |--dv/
      |      +-- agents             # Slave VIP's
      |      +-- env                # soc top env
      |      +-- tests              # sv tests
      |      +-- top                # TB top files
      |      +-- pkg                # packages
      |      +-- mmu_checker        # mmu chekcer
      |      +-- mem_checker        # memoy map cheker
      |
      |--c_test/
      |      +-- bin                # executables
      |      +-- include            # C API, header and exception files
      |      +-- tests              # C tests
      |
      |--sim/ 
             +-- cfg/               # RTL/TB file lists and simulation configuration files 
             +-- Makefile           # Top-level Makefile used to build and run simulations 
             +-- scripts            # Linker and scripts path
             +-- results            # Run log path
             +-- README.md          # Simulation usage documentation 
             +-- <run-output>/      # Simulation-generated files/logs


##Simulation flow
        Make Command 
            | 
            v 
 Read Simulation Configuration 
            | 
            v 
    Read RTL/TB File Lists 
            | 
            v 
   Compile RTL and Testbench 
            | 
            v 
   Elaborate SoC Testbench 
            | 
            v 
    Build/Load C Test
            | 
            v 
    Start Simulation 
            | 
            v 
       SoC Boot Flow
            |
            v
    Execute Selected Test 
            | 
            v 
Generate Log / Waveform / Results


##Usage

All SoC simulations are launched from the sim directory.

Move to the simulation directory:

>>cd sim

The top-level Makefile is used to compile and run the SoC simulation.

Run the basic RV32I configuration using:

>>make MODE=pinaka                                            #This will run default basic_mmio_test.c with soc_base_test.sv
>>make MODE=pinaka C_TEST=<c_test> SOC_TEST=<uvm_test>        #This ill run simulation with c_test and uvm_test provided

Where:

MODE selects the simulation/build configuration.
C_TEST overrides the existing basic c test.
SOC_TEST overrides the exising sv test.

##Important files
$ROOT/dv/tb/top/tb_top.v                # Top odule instantiation , clk/reset generation, handshake mechanism, dump waves
$ROOT/dv/tb/agents/*                    # Slave agents like SPI,I2C,UART whih connects to external worldand JTAG BFM and its agent to talk to debug module
$ROOT/sim/Makefile                      # Top level make file used to compile and generate .hex file for the C test provided and Run the simulation on Xcelium
$ROOT/c_tests/bin/*                     # generated .bin, .elf, .hex, .disas are sored here 
$ROOT/c_tests/include/peripheral.c      # Contains c API's to write and read from memories, handshake mechanism, print mechanism are created here
