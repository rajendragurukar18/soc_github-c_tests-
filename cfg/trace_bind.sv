bind rv32i_core trace_log u_trace_log   (
   
    .clk(clk),
    .rst(rst),
    .pc(pc_ex),
    .instruction(instruction),
    .stall(stall_by_mmu),
    .flush(hazard_id_ex_flush || hazard_if_id_flush),
    .branch(branch_ex_wires),
    .jump(jalr_ex || jal_ex),
    .regwrite(wb_write_en),
    .mem_write(mem_write_en),
    .mem_read(mem_read_en),
    .rd(wb_write_addr),
    .rd_data(wb_write_data),
    .mem_addr(data_mem_address),
    .mem_wdata(data_from_mem),
    .csr_write_en(csr_read_en_o),
    .csr_wd(csr_addr_o),
    .csr_rd(csr_write_data_o)
);
