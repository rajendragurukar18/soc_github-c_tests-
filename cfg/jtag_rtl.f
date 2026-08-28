
../rtl/common/apb_slave_psel_wrapper.v


../rtl/common/axi_master_wrapper/axi_top.v
../rtl/common/axi_master_wrapper/axi_rw_engine.v
../rtl/common/axi_master_wrapper/axi_sr_wrapper.v


../rtl/common/axi_slave_with_data_memory/axi_4lite_slave.v  
../rtl/common/axi_slave_with_data_memory/axi_datamem_wrapper.v  


../rtl/common/axi_slave_with_instruction_memory/axi_instmem_wrapper.v


../rtl/common/mem/instruction_memory.v 
../rtl/common/mem/data_memory.v


../rtl/ip/mmu/arbiter.sv              
../rtl/ip/mmu/l2tlb.sv                
../rtl/ip/mmu/prefetcher.sv           
../rtl/ip/mmu/replace_1_port_itlb.sv  
../rtl/ip/mmu/tlb_ctrl.sv 
../rtl/ip/mmu/dtlb.sv                 
../rtl/ip/mmu/lookup.sv               
../rtl/ip/mmu/ptw.sv                  
../rtl/ip/mmu/replace_2_port.sv       
../rtl/ip/mmu/tlb_top.sv 
../rtl/ip/mmu/itlb.sv                             
../rtl/ip/mmu/replace_1_port_dtlb.sv  
../rtl/ip/mmu/mmu_core.sv 

../rtl/ip/basic_isa/rv32i_core.v 
../rtl/ip/basic_isa/pc_reg.v
../rtl/ip/basic_isa/if_stage_simple_btb.v
../rtl/ip/basic_isa/dynamic_branch_predictor.v
../rtl/ip/basic_isa/btb_file.v
../rtl/ip/basic_isa/btb_read.v
../rtl/ip/basic_isa/btb_write.v
../rtl/ip/basic_isa/btb.v
../rtl/ip/basic_isa/register_file.v
../rtl/ip/basic_isa/control_unit.v
../rtl/ip/basic_isa/top_decode.v
../rtl/ip/basic_isa/decode_unit.v
../rtl/ip/basic_isa/arithmetic_unit32.v
../rtl/ip/basic_isa/logical_unit32.v
../rtl/ip/basic_isa/shift_unit32.v
../rtl/ip/basic_isa/compare_unit32.v
../rtl/ip/basic_isa/branch_jump_unit.v
../rtl/ip/basic_isa/alu_top32.v
../rtl/ip/basic_isa/forwarding_unit.v
../rtl/ip/basic_isa/execute_stage.v
../rtl/ip/basic_isa/ex_mem_pipe.v
../rtl/ip/basic_isa/load_datapath.v
../rtl/ip/basic_isa/store_datapath.v
../rtl/ip/basic_isa/data_mem_top.v
../rtl/ip/basic_isa/mem_stage.v
../rtl/ip/basic_isa/mem_wb_pipe.v
../rtl/ip/basic_isa/wb_stage.v
../rtl/ip/basic_isa/if_id_pipe.v
../rtl/ip/basic_isa/id_ex_pipe.v
../rtl/ip/basic_isa/hazard_unit.v


../rtl/ip/I2C/I2C_MASTER.sv
../rtl/ip/I2C/I2C_REG.sv
../rtl/ip/I2C/I2C_WRAP.sv


../rtl/ip/SPI/SPI_master.v
../rtl/ip/SPI/spi_reg.v
../rtl/ip/SPI/spi_wrapper.v


../rtl/ip/UART/baud_gen.sv       
../rtl/ip/UART/fcr.sv            
../rtl/ip/UART/ndff_sync.sv      
../rtl/ip/UART/regs.sv           
../rtl/ip/UART/stop_gen.sv       
../rtl/ip/UART/tx_async_fifo.sv  
../rtl/ip/UART/demux.sv          
../rtl/ip/UART/lcr.sv            
../rtl/ip/UART/parity.sv         
../rtl/ip/UART/rx_async_fifo.sv  
../rtl/ip/UART/stop.sv           
../rtl/ip/UART/tx_top.sv         
../rtl/ip/UART/dlh.sv            
../rtl/ip/UART/mdr.sv            
../rtl/ip/UART/piso.sv           
../rtl/ip/UART/rx_fsm.sv         
../rtl/ip/UART/thr.sv            
../rtl/ip/UART/uart_top.sv       
../rtl/ip/UART/dll.sv            
../rtl/ip/UART/mux.sv            
../rtl/ip/UART/rbr.sv            
../rtl/ip/UART/rx_top.sv         
../rtl/ip/UART/tsr_controler.sv
../rtl/ip/UART/wls.sv
../rtl/ip/UART/rx_sync.sv

../rtl/ip/axi2apb_bridge/axi_typedef_pkg.sv   
../rtl/ip/axi2apb_bridge/apb_master.sv        
../rtl/ip/axi2apb_bridge/async_fifo_read.sv   
../rtl/ip/axi2apb_bridge/axi_slave.sv         
../rtl/ip/axi2apb_bridge/bridge_ndff_sync.sv         
../rtl/ip/axi2apb_bridge/arbiter.sv           
../rtl/ip/axi2apb_bridge/async_fifo_write.sv  
../rtl/ip/axi2apb_bridge/top_bridge.sv


../rtl/ip/csr/soc_csr_top.v
../rtl/ip/csr/soc_csr_read_mux.v      
../rtl/ip/csr/soc_csr_reg_file.v 

../rtl/ip/debug_module/DM_ace.v               
../rtl/ip/debug_module/dmi_transaction_fsm.v  
../rtl/ip/debug_module/DTM_cdc.v              
../rtl/ip/debug_module/jtag_tap_controller.v   
../rtl/ip/debug_module/dmi_address_decoder.v  
../rtl/ip/debug_module/dm_program_buffer.v    
../rtl/ip/debug_module/dtmcs_dr.v             
../rtl/ip/debug_module/jtag_tdo_mux.v         
../rtl/ip/debug_module/dmi_data_register.v    
../rtl/ip/debug_module/DM_reg.v               
../rtl/ip/debug_module/hart_fsm.v             
../rtl/ip/debug_module/sba_addr_decoder.v     
../rtl/ip/debug_module/dmi_request.v          
../rtl/ip/debug_module/dm_reset_ctrl.v        
../rtl/ip/debug_module/jtag_idcode_dr.v       
../rtl/ip/debug_module/sba_cdc.v              
../rtl/ip/debug_module/dmi_response_buffer.v  
../rtl/ip/debug_module/DTM_bypass.v           
../rtl/ip/debug_module/jtag_ir.v              
../rtl/ip/debug_module/sba_fsm.v
../rtl/ip/debug_module/top_upd.v

../rtl/common/watchdog_timer.sv

../rtl/common/pte_memory_wrapper/pte_controller.v  
../rtl/common/mem/pte_memory.v
../rtl/common/pte_memory_wrapper/pte_wrapper.v


../rtl/top/pinaka.sv
     

