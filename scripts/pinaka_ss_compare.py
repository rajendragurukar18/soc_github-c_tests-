#!/usr/bin/env python3

import re
import sys

# ============================================================
# Usage
# ============================================================

if len(sys.argv) != 3:
    print("Usage:")
    print("python pinaka_compare.py spike_trace.log rtl_trace.log")
    sys.exit(1)

spike_file = sys.argv[1]
rtl_file   = sys.argv[2]



   
# ============================================================
# Regex
# ============================================================

csr_pattern = re.compile(
r'''
.*?
\d+:\s+
\d+\s+
(0x[0-9a-fA-F]+)\s+
\((0x[0-9a-fA-F]+)\)

(?:\s+x(\d+)\s+
(0x[0-9a-fA-F]+))?

\s+
(c\d+_[a-zA-Z0-9_]+)

\s+
(0x[0-9a-fA-F]+)
''',
re.VERBOSE
)


reg_pattern = re.compile(
r'''
.*?
\d+:\s+
\d+\s+
(0x[0-9a-fA-F]+)\s+
\((0x[0-9a-fA-F]+)\)\s+
x(\d+)\s+
(0x[0-9a-fA-F]+)
''',
re.VERBOSE
)


store_pattern = re.compile(
r'''
.*?
\d+:\s+
\d+\s+
(0x[0-9a-fA-F]+)\s+
\((0x[0-9a-fA-F]+)\)\s+
mem\s+
(0x[0-9a-fA-F]+)\s+
(0x[0-9a-fA-F]+)
''',
re.VERBOSE
)

load_x0_pattern = re.compile(
r'''
.*?
\d+:\s+
\d+\s+
(0x[0-9a-fA-F]+)\s+
\((0x[0-9a-fA-F]+)\)\s+
mem\s+
(0x[0-9a-fA-F]+)
\s*$
''',
re.VERBOSE
)

branch_pattern = re.compile(
r'''
.*?
\d+:\s+
\d+\s+
(0x[0-9a-fA-F]+)\s+
\((0x[0-9a-fA-F]+)\)
\s*$
''',
re.VERBOSE
)


# ============================================================
# Parse Trace
# ============================================================

def parse_trace(filename,is_spike=False):

    parsed=[]

    with open(filename,"r") as f:

        for idx, line in enumerate(f):

            line = line.strip()

            if not line:
                continue

            # Skip first 2 lines of RTL trace
            if not is_spike and idx < 2:
                continue

            # ------------------------------------
            # Skip bootrom
            # ------------------------------------

            if is_spike:

                pc_match=re.search(
                r'0x([0-9a-fA-F]+)',
                line
                )

                if pc_match:

                    pc=int(
                    pc_match.group(1),
                    16
                    )

                    if pc<0x00000000:
                        continue


            # ====================================================
            # CSR FIRST
            # Must be before REG
            # ====================================================

            m=csr_pattern.match(line)

            if m:

                rd=None
                data=None

                if m.group(3):

                    rd=int(m.group(3))
                    data=m.group(4).lower()

                parsed.append({

                    "type":"CSR",

                    "pc":m.group(1).lower(),
                    "instr":m.group(2).lower(),

                    "rd":rd,
                    "data":data,

                    "csr_name":m.group(5),
                    "csr_data":m.group(6).lower(),

                    "raw":line
                })

                continue


            # ====================================================
            # REG
            # ====================================================

            m=reg_pattern.match(line)

            if m:

                parsed.append({

                    "type":"REG",

                    "pc":m.group(1).lower(),
                    "instr":m.group(2).lower(),

                    "rd":int(m.group(3)),
                    "data":m.group(4).lower(),

                    "raw":line
                })

                continue


            # ====================================================
            # STORE
            # ====================================================

            m=store_pattern.match(line)

            if m:

                parsed.append({

                    "type":"STORE",

                    "pc":m.group(1).lower(),
                    "instr":m.group(2).lower(),

                    "mem_addr":m.group(3).lower(),
                    "mem_data":m.group(4).lower(),

                    "raw":line
                })

                continue


            # ====================================================
            # BRANCH
            # ====================================================

            m = branch_pattern.match(line)

            if m:

                instr_hex = m.group(2).lower()
 
                parsed.append({

                    "type"  : "BRANCH",
                    "pc"    : m.group(1).lower(),
                    "instr" : instr_hex,
                    "raw"   : line
                })
 
                continue
            # ====================================================
            # LOAD TO X0
            # ====================================================

            m = load_x0_pattern.match(line)

            if m:

                parsed.append({

                    "type":"LOAD_X0",

                    "pc":m.group(1).lower(),
                    "instr":m.group(2).lower(),

                    "mem_addr":m.group(3).lower(),

                    "raw":line
                })

                continue


    return parsed


# ============================================================
# Load files
# ============================================================

spike=parse_trace(spike_file,True)
rtl=parse_trace(rtl_file,False)


print("="*80)
print("TRACE COMPARE")
print("="*80)

print("SPIKE entries :",len(spike))
print("RTL entries   :",len(rtl))


# ============================================================
# Compare
# ============================================================

i=0
j=0

match=0
mismatch=0

while i<len(spike) and j<len(rtl):

    s=spike[i]
    r=rtl[j]


    
    if s["type"]!=r["type"]:

        mismatch+=1

        print("\n[TYPE MISMATCH]")

        print("SPIKE :",s["raw"])
        print("RTL   :",r["raw"])

        i+=1
        j+=1
        continue


    errors=[]


    if s["type"]=="REG":

        if s["pc"]!=r["pc"]:
            errors.append("PC")

        if s["instr"]!=r["instr"]:
            errors.append("INSTR")

        if s["rd"]!=r["rd"]:
            errors.append("RD")

        if s["data"]!=r["data"]:
            errors.append("DATA")


    elif s["type"]=="STORE":

        if s["pc"]!=r["pc"]:
            errors.append("PC")

        if s["instr"]!=r["instr"]:
            errors.append("INSTR")

        if s["mem_addr"]!=r["mem_addr"]:
            errors.append("MEM_ADDR")

        if int(s["mem_data"],16)!=int(r["mem_data"],16):
            errors.append("MEM_DATA")


    elif s["type"]=="BRANCH":

        if s["pc"]!=r["pc"]:
            errors.append("PC")

        if s["instr"]!=r["instr"]:
            errors.append("INSTR")


    elif s["type"]=="LOAD_X0":

        if s["pc"] != r["pc"]:
            errors.append("PC")

        if s["instr"] != r["instr"]:
            errors.append("INSTR")

        if s["mem_addr"] != r["mem_addr"]:
            errors.append("MEM_ADDR")


    elif s["type"]=="CSR":

        if s["pc"]!=r["pc"]:
            errors.append("PC")

        if s["instr"]!=r["instr"]:
            errors.append("INSTR")

        if s["rd"]!=r["rd"]:
            errors.append("RD")

        

        if s["csr_name"]!=r["csr_name"]:
            errors.append("CSR_NAME")

        hardcoded_csrs = [
            "c773_mtvec",
            "c768_mstatus",
            "c769_misa"
        ]

        if s["csr_name"] in hardcoded_csrs:

    # Ignore rd/data mismatch
            pass

        else:

            if s["data"] != r["data"]:
                errors.append("DATA")

            if s["csr_data"] != r["csr_data"]:
                errors.append("CSR_DATA")


    if len(errors)==0:

        match+=1

        print"\n[MATCH]"
        print"SPIKE :",s["raw"]
        print"RTL   :",r["raw"]

    else:

        mismatch+=1

        print("\n[%s MISMATCH]"%s["type"])

        print(
        "Mismatch Fields : %s"
        %(", ".join(errors))
        )

        print"SPIKE :",s["raw"]
        print"RTL   :",r["raw"]


    i+=1
    j+=1


print("\n"+"="*80)
print("TOTAL MATCHES    :",match)
print("TOTAL MISMATCHES :",mismatch)
print("="*80)

