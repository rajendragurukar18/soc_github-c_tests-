#!/bin/bash

MODE=$1
ISA=$2
RUNS=${3:-100}

TIMESTAMP=$(date +%Y%m%d_%H%M%S)
REG_DIR="regression_${MODE}_${TIMESTAMP}"

PASS_COUNT=0
FAIL_COUNT=0

SUMMARY_FILE="$REG_DIR/summary.txt"
REPORT_FILE="$REG_DIR/final_report.txt"

mkdir -p "$REG_DIR"

echo "Cleaning Xcelium locks..."

cd ~/Desktop/PINAKA/third_party/riscv-dv || exit 1
rm -rf xcelium.d INCA_libs

cd ~/Desktop/PINAKA/sim || exit 1
rm -rf xcelium.d

echo "Clean done"
echo "----------------"


echo "RUN_NAME | RESULT | SEED" > "$SUMMARY_FILE"
echo "------------------------" >> "$SUMMARY_FILE"


echo ""
echo "====================================="
echo "Regression Started"
echo "MODE : $MODE"
echo "ISA  : $ISA"
echo "RUNS : $RUNS"
echo "====================================="


for ((i=1;i<=RUNS;i++))
do

    SEED=$RANDOM

    PREFIX="${MODE}_${SEED}"
    RUN_NAME="${MODE}_${SEED}"

    RUN_DIR="$REG_DIR/$RUN_NAME"

    mkdir -p "$RUN_DIR"

    echo ""
    echo "========== RUN $i ($RUN_NAME) =========="

    make MODE=$MODE SEED=$SEED ISA="$ISA" \
    > "$REG_DIR/${RUN_NAME}.log" 2>&1


   

    CMP_LOG="results/logs/${PREFIX}/compare.log"

    WAIT_TIME=0
    MAX_WAIT=120

    while [ ! -f "$CMP_LOG" ] && [ $WAIT_TIME -lt $MAX_WAIT ]
    do
        sleep 1
        WAIT_TIME=$((WAIT_TIME + 1))
    done

    if [ ! -f "$CMP_LOG" ]
    then

        echo "RUN $i : FAIL (NO_COMPARE)"

        echo "$RUN_NAME | FAIL (NO_COMPARE) | $SEED" \
        >> "$SUMMARY_FILE"

        ((FAIL_COUNT++))




    #######################################################
    # ATOMIC
    #######################################################

    elif [ "$MODE" = "atomic" ]
    then

        PC_FAIL=$(grep "^PC" "$CMP_LOG" | awk '{print $7}')
        INSTR_FAIL=$(grep "^INSTR" "$CMP_LOG" | awk '{print $7}')
        RD_FAIL=$(grep "^RD" "$CMP_LOG" | awk '{print $7}')
        WB_FAIL=$(grep "^WB" "$CMP_LOG" | awk '{print $7}')
        MEM_ADDR_FAIL=$(grep "^MEM_ADDR" "$CMP_LOG" | awk '{print $7}')
        MEM_DATA_FAIL=$(grep "^MEM_DATA" "$CMP_LOG" | awk '{print $7}')

        PC_FAIL=${PC_FAIL:-0}
        INSTR_FAIL=${INSTR_FAIL:-0}
        RD_FAIL=${RD_FAIL:-0}
        WB_FAIL=${WB_FAIL:-0}
        MEM_ADDR_FAIL=${MEM_ADDR_FAIL:-0}
        MEM_DATA_FAIL=${MEM_DATA_FAIL:-0}


        if [ "$PC_FAIL" -eq 0 ] && \
           [ "$INSTR_FAIL" -eq 0 ] && \
           [ "$RD_FAIL" -eq 0 ] && \
           [ "$MEM_ADDR_FAIL" -eq 0 ] && \
           [ "$MEM_DATA_FAIL" -eq 0 ] && \
           [ "$WB_FAIL" -le 1 ]
        then

            echo "RUN $i : PASS"

            echo "$RUN_NAME | PASS | $SEED" \
            >> "$SUMMARY_FILE"

            ((PASS_COUNT++))

        else

            echo "RUN $i : FAIL"

            echo "$RUN_NAME | FAIL | $SEED" \
            >> "$SUMMARY_FILE"

            ((FAIL_COUNT++))

        fi




    #######################################################
    # COMPRESSED
    #######################################################

    elif [ "$MODE" = "compressed" ]
    then

        TOTAL_FAILED=$(grep "Total Failed" "$CMP_LOG" \
            | awk -F":" '{print $2}' \
            | tr -d " ")


        TOTAL_FAILED=${TOTAL_FAILED:-1}


        if [ "$TOTAL_FAILED" = "0" ]
        then

            echo "RUN $i : PASS"

            echo "$RUN_NAME | PASS | $SEED" \
            >> "$SUMMARY_FILE"

            ((PASS_COUNT++))

        else

            echo "RUN $i : FAIL"

            echo "$RUN_NAME | FAIL | $SEED" \
            >> "$SUMMARY_FILE"

            ((FAIL_COUNT++))

            echo ""
            echo "----- COMPRESSED FAIL INFO -----"

            grep -E \
            "FAIL|FAILED|MISMATCH|ERROR" \
            "$CMP_LOG"

        fi




    #######################################################
    # PINAKA MODE
    #######################################################

    elif [ "$MODE" = "pinaka_ss" ]
    then

        TOTAL_MISMATCHES=$(grep "TOTAL MISMATCHES" "$CMP_LOG" \
            | grep -o '[0-9]\+')
            


        TOTAL_MISMATCHES=${TOTAL_MISMATCHES:-999}


        if [ "$TOTAL_MISMATCHES" -eq 0 ]
        then

            echo "RUN $i : PASS"

            echo "$RUN_NAME | PASS | $SEED" \
            >> "$SUMMARY_FILE"

            ((PASS_COUNT++))

        else

            echo "RUN $i : FAIL"

            echo "$RUN_NAME | FAIL | $SEED" \
            >> "$SUMMARY_FILE"

            ((FAIL_COUNT++))

            echo ""
            echo "----- PINAKA FAIL INFO -----"

            awk '
            /^\[(REG|CSR|STORE|BRANCH|TYPE).*MISMATCH\]$/ {
                p=1
                print
                next
            }

            p {
                print

                if ($0 ~ /^RTL[[:space:]]*:/) {
                    print ""
                    p=0
                }
            }
            ' "$CMP_LOG"
        fi




    #######################################################
    # Default
    #######################################################

    else

        if grep -q \
            "ALL INSTRUCTIONS MATCHED" \
            "$CMP_LOG"
        then

            echo "RUN $i : PASS"

            echo "$RUN_NAME | PASS | $SEED" \
            >> "$SUMMARY_FILE"

            ((PASS_COUNT++))

        else

            echo "RUN $i : FAIL"

            echo "$RUN_NAME | FAIL | $SEED" \
            >> "$SUMMARY_FILE"

            ((FAIL_COUNT++))
        fi

    fi


    cp "$REG_DIR/${RUN_NAME}.log" \
       "$RUN_DIR/" 2>/dev/null

    cp -r "results/logs/${PREFIX}" \
          "$RUN_DIR/" 2>/dev/null

done



###########################################################
# FINAL REPORT
###########################################################

PASS_PERCENT=$((PASS_COUNT*100/RUNS))


cat > "$REPORT_FILE" << EOF

=====================================
        REGRESSION REPORT
=====================================

MODE       : $MODE
ISA        : $ISA
TOTAL RUNS : $RUNS

PASS COUNT : $PASS_COUNT
FAIL COUNT : $FAIL_COUNT
PASS %     : $PASS_PERCENT%

=====================================

EOF



echo ""
echo "====================================="
echo "FINAL SUMMARY"
echo "====================================="

echo "PASS : $PASS_COUNT"
echo "FAIL : $FAIL_COUNT"
echo "PASS % : $PASS_PERCENT%"

echo ""
echo "Summary : $SUMMARY_FILE"
echo "Report  : $REPORT_FILE"

