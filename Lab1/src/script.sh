#!/bin/bash

IMG_DIR="../images"
RUNS=5

make

for img in "$IMG_DIR"/*ppm; do

    echo "processing $(basename "$img")"

    sum_read=0
    sum_smoothen=0
    sum_details=0
    sum_sharpen=0
    sum_write=0

    for((i=0;i<RUNS;i++)); do

        out_file="out.ppm"

        output=$(./a.out "$img" "$out_file")

        read_time=$(echo "$output" | grep "file read" | awk '{print $4}')
        smoothen_time=$(echo "$output" | grep "smooth" | awk '{print $3}')
        details_time=$(echo "$output" | grep "details" | awk '{print $3}')
        sharpen_time=$(echo "$output" | grep "sharp" | awk '{print $3}')
        write_time=$(echo "$output" | grep "File write" | awk '{print $4}')

        sum_read=$(echo "$sum_read + $read_time" | bc)
        sum_smoothen=$(echo "$sum_smoothen + $smoothen_time" | bc)
        sum_details=$(echo "$sum_details + $details_time" | bc)
        sum_sharpen=$(echo "$sum_sharpen + $sharpen_time" | bc)
        sum_write=$(echo "$sum_write + $write_time" | bc)
    done

    avg_read=$(echo "scale=4; $sum_read / $RUNS" | bc)
    avg_smoothen=$(echo "scale=4; $sum_smoothen / $RUNS" | bc)
    avg_details=$(echo "scale=4; $sum_details / $RUNS" | bc)
    avg_sharpen=$(echo "scale=4; $sum_sharpen / $RUNS" | bc)
    avg_write=$(echo "scale=4; $sum_write / $RUNS" | bc)


    echo "avg read time : $avg_read"
    echo "avg smoothen time : $avg_smoothen"
    echo "avg details time : $avg_details"
    echo "avg sharpen time : $avg_sharpen"
    echo "avg write time : $avg_write"

done

rm out.ppm
make clean