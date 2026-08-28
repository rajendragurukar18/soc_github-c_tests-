module trace_log            (
    input logic        clk,
    input logic        rst,

     input logic [31:0] pc,
    input logic [31:0] instruction,

    // CONTROL
    input logic        stall,
    input logic        flush,
    input logic        branch,
    input logic        jump,

    input logic        regwrite,
    input logic        mem_write,
    input logic        mem_read,

    // REGISTER gpr
    input logic [4:0]  rd,
    input logic [31:0] rd_data,

    // MEMORY 
    input logic [31:0] mem_addr,
    input logic [31:0] mem_wdata,

    // CSR
    input logic         csr_write_en,
    input logic [11:0]  csr_wd,
    input logic [31:0]  csr_rd



);


integer fd;
string trace_file;

// DELAY PIPELINE

logic [31:0] pc_d1, pc_d2;// pc_d3, pc_d4;
logic [31:0] instr_d1, instr_d2, instr_d3, instr_d4;
logic branch_1,branch_2,branch_3;
logic jump_1,jump_2,jump_3;

logic valid_d1;
logic valid_d2, valid_d3, valid_d4;
logic [11:0] csr_wd_1,csr_wd_2;
logic [31:0] csr_rd_1,csr_rd_2;
logic csr_write_en_1,csr_write_en_2,csr_write_en_3;
logic flush_d1;


initial begin
 if (!$value$plusargs("trace_file=%s", trace_file)) begin
        trace_file = "rtl_trace.log";
    end

    fd = $fopen(trace_file, "w");

    if (fd == 0) begin
        $display("ERROR: Cannot open trace file");
        $finish;
    end

    $display("RTL TRACE FILE = %s", trace_file);

end
always_comb begin
    valid_d1 = !(flush ||flush_d1);
end
always @(posedge clk) begin

    if (rst) begin

       // valid_d1 <= 0;
        //valid_d2 <= 0;
        //valid_d3 <= 0;
        //valid_d4 <= 0;

        pc_d1 <= 0;
        pc_d2 <= 0;
       

        instr_d1 <= 32'h13;
        instr_d2 <= 32'h13;
        instr_d3 <= 32'h13;
        instr_d4 <= 32'h13;

        branch_1 <= 0;
        branch_2 <= 0;
        branch_3 <= 0;

        jump_1 <= 0;
        jump_2 <= 0;
        jump_3 <= 0;

        csr_wd_1 <=0;
        csr_wd_2 <=0;
flush_d1<=0;

csr_rd_1 <=0;
csr_rd_2 <=0;

csr_write_en_1<=0;
csr_write_en_2<=0;
csr_write_en_3<=0;

    end

else if (!stall) begin

    pc_d1    <= pc;
    instr_d1 <= instruction;
    flush_d1<=flush;

    //  FLUSH 

if(flush ||flush_d1 ) begin

   // valid_d1 <= 0;

   
    
   // instr_d1 <= 32'h00000013; //NOP
   // instr_d2<=32'h00000013;
    branch_1 <= 0;
    branch_2<=0;
    jump_1 <= 0;
    jump_2<=0;
    csr_wd_1 <= 0;
    csr_rd_1 <= 0;
    csr_write_en_1  <= 0;
end

else begin

   // valid_d1 <= 1;
    
    pc_d1 <= pc;
   
    instr_d1 <= instruction;
    branch_1      <= branch;
    jump_1<=jump;
    csr_wd_1       <= csr_wd;
    csr_rd_1       <= csr_rd;
    csr_write_en_1 <= csr_write_en;

end

// PIPELINE SHIFT

            valid_d2 <= valid_d1;
            valid_d3 <= valid_d2;
            valid_d4 <= valid_d3;

    
    pc_d2 <= pc_d1;
   // pc_d3 <= pc_d2;
    //pc_d4 <= pc_d3;

    instr_d2 <= instr_d1;
    instr_d3 <= instr_d2;
    instr_d4 <= instr_d3;

    valid_d2 <= valid_d1;
    valid_d3 <= valid_d2;
    valid_d4 <= valid_d3;

    branch_1<=branch;
    branch_2<=branch_1;
    branch_3<=branch_2;

    jump_1 <= jump;
    jump_2 <= jump_1;
    jump_3 <= jump_2;

    csr_wd_2<=csr_wd_1;

    csr_rd_1<=csr_rd;
    csr_rd_2<=csr_rd_1;

    csr_write_en_2<=csr_write_en_1;
    csr_write_en_3<=csr_write_en_2;


end

end

function string csr_name(input [11:0] addr);

begin
    case(addr)

        12'h300: csr_name="c768_mstatus";
        12'h304: csr_name="c772_mie";
        12'h305: csr_name="c773_mtvec";
        12'h340: csr_name="c832_mscratch";
        12'h341: csr_name="c833_mepc";
        12'h342: csr_name="c834_mcause";
        12'h343: csr_name="c835_mtval";
        12'h344: csr_name="c836_mip";
        12'hF14: csr_name="c3860_mhartid";

        default:
            csr_name=$sformatf("c%0d",addr);

    endcase
end

endfunction

logic csr_modify;

assign csr_modify =

(
    // CSRRW
    (instr_d4[14:12]==3'b001) ||

    // CSRRWI
    (instr_d4[14:12]==3'b101) ||

    // CSRRS rs1!=x0
    ((instr_d4[14:12]==3'b010) &&
     (instr_d4[19:15]!=5'd0)) ||

    // CSRRC rs1!=x0
    ((instr_d4[14:12]==3'b011) &&
     (instr_d4[19:15]!=5'd0)) ||

    // CSRRSI uimm!=0
    ((instr_d4[14:12]==3'b110) &&
     (instr_d4[19:15]!=5'd0)) ||

    // CSRRCI uimm!=0
    ((instr_d4[14:12]==3'b111) &&
     (instr_d4[19:15]!=5'd0))
);


always @(posedge clk) begin

    if (valid_d4) begin

        
        // STORE
        
        if (mem_write && regwrite==0 ) begin

            $fwrite(fd,"core   0: 3 0x%08x (0x%08x) mem 0x%08x 0x%08x\n",
                pc_d2,
                instr_d4,
                mem_addr,
                mem_wdata
            );
       end
        
       // LOAD
    
        else if (mem_read) begin

            $fwrite(fd,"core   0: 3 0x%08x (0x%08x) x%0d 0x%08x mem 0x%08x\n",
                pc_d2,
                instr_d4,
                rd,
                rd_data,
                mem_addr
            );

        end

        // BRANCH 
        

        else if (branch_2 ) begin

            $fwrite(fd,"core   0: 3 0x%08x (0x%08x)\n",
                pc_d2,
                instr_d4
            );
        end
// JUMP (JAL/JALR)

else if (jump_2) begin

    
        $fwrite(fd,
        "core   0: 3 0x%08x (0x%08x) x%0d 0x%08x\n",
        pc_d2,
        instr_d4,
        rd,
        rd_data
        );

    end

    
         
  
else if (valid_d4 && csr_write_en_2 &&instr_d4[6:0]==7'b1110011 && instr_d4[14:12]!=3'b000) begin

    
    if(csr_modify) begin

        // CSR + GPR

        if(regwrite && (rd!=0)) begin

            $fwrite(fd,"core   0: 3 0x%08x (0x%08x) x%0d 0x%08x %s 0x%08x\n",

            pc_d2,
            instr_d4,
            rd,
            rd_data,
            csr_name(instr_d4[31:20]),
            csr_rd_2
            );

        end

        // CSR only

        else begin

            $fwrite(fd,"core   0: 3 0x%08x (0x%08x) %s 0x%08x\n",

            pc_d2,
            instr_d4,
            csr_name(instr_d4[31:20]),
            csr_rd_2
            );

        end

    end  

else begin

    //  GPR write
    if(regwrite && (rd!=0)) begin

        $fwrite(fd, "core   0: 3 0x%08x (0x%08x) x%0d 0x%08x\n",

        pc_d2,
        instr_d4,
        rd,
        rd_data
        );

    end

    // No GPR write
    else begin

        $fwrite(fd,"core   0: 3 0x%08x (0x%08x)\n",

        pc_d2,
        instr_d4
        );

    end

end

end


// ALU/CSR/JAL
       
        else if (regwrite) begin

            $fwrite(fd,"core   0: 3 0x%08x (0x%08x) x%0d 0x%08x\n",
                pc_d2,
                instr_d4,
                rd,
                rd_data
            );
        end
        
else begin
   // fence, nop, ecall, ebreak
   $fwrite(fd,
      "core   0: 3 0x%08x (0x%08x)\n",
      pc_d2,
      instr_d4);
end
    
    
    end
end
endmodule
