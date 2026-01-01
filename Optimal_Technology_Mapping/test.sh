#!/bin/bash
# Colors for output
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# ABC executable path
ABC="./external/abc"

# Function to extract maximum K from BLIF file (optimized)
extract_max_k() {
    local blif_file="$1"
    # Use grep and awk for faster processing
    # NF-2 because: total fields - .names field - output field = input count
    grep "^\.names " "$blif_file" | awk '{print NF-2}' | sort -n | tail -1
}

# Create output directory if it doesn't exist
mkdir -p output
# Create logs directory if it doesn't exist
mkdir -p logs

# Test values for k (from 2 to 10)
K_VALUES=(2 6 9)  # You can adjust this to test multiple k values: e.g. (2 4 6 8 10)

echo -e "${YELLOW}Starting tests for logic mapper implementation...${NC}"
echo "=================================="

# Count total and passed tests
TOTAL_TESTS=0
PASSED_TESTS=0

# Loop through each k value
for k in "${K_VALUES[@]}"; do
    echo -e "${YELLOW}Testing with k = $k${NC}"
    echo "----------------------------------"
    
    # Process each test case in testcase directory
    for test_file in ./testcase/*.blif; do
        # Extract base filename
        base_name=$(basename "$test_file")
        output_file="./output/k${k}_${base_name}"
        log_file="./logs/k${k}_${base_name%.blif}.log"
        
        echo -n "Testing $base_name: "
        TOTAL_TESTS=$((TOTAL_TESTS + 1))
        
        # Run the mapper and redirect stdout to log file
        timeout 60s ./bin/map -k $k "$test_file" "$output_file" > "$log_file" 2>&1
        code=$?
        if [ $code -eq 124 ]; then
            echo -ne "(timeout) "
        elif [ $code -ne 0 ]; then
            echo -ne "    (runtime error) "
        fi
        
        if [ $? -ne 0 ]; then
            echo -e "${RED}FAILED${NC} (mapping failed)"
            continue
        fi
        
        # Check if output file exists
        if [ ! -f "$output_file" ]; then
            echo -e "${RED}FAILED${NC} (output file not generated)"
            continue
        fi
        
        # Extract maximum K from output file and validate
        actual_max_k=$(extract_max_k "$output_file")
        
        # Check if K constraint is satisfied
        if [ $actual_max_k -gt $k ]; then
            echo -e "${RED}FAILED${NC} (K constraint violated: found K=$actual_max_k > required K=$k)"
            continue
        fi
        
        # Use ABC to check equivalence with dcec (no temporary file needed)
        abc_output=$($ABC -c "dcec $output_file $test_file" 2>&1)
        
        # Check for equivalence
        if echo "$abc_output" | grep -q "Networks are equivalent."; then
            # Get statistics from the output file (no temporary file needed)
            stats_output=$($ABC -c "read_blif $output_file; print_stats" 2>&1)
            
            # Extract LUT count and level from stats output
            # Look for pattern like "nd =   519" and "lev = 10"
            lut_count=$(echo "$stats_output" | grep -o "nd *= *[0-9]*" | awk -F= '{print $2}' | sed 's/^[ \t]*//' | tail -1)
            circuit_level=$(echo "$stats_output" | grep -o "lev *= *[0-9]*" | awk -F= '{print $2}' | sed 's/^[ \t]*//' | tail -1)
            
            # Set default values if extraction failed
            if [ -z "$lut_count" ]; then
                lut_count="-"
            fi
            if [ -z "$circuit_level" ]; then
                circuit_level="-"
            fi
            
            # Calculate cost if both values are available
            if [ "$lut_count" != "-" ] && [ "$circuit_level" != "-" ]; then
                cost=$((circuit_level * lut_count))
            else
                cost="-"
            fi
            
            echo -e "${GREEN}PASSED${NC}"
            # Output formatted lines with 4-space indentation
            echo -e "    |LUTs| = $lut_count, Level = $circuit_level, Cost = Level*|LUTs| = $cost"
            PASSED_TESTS=$((PASSED_TESTS + 1))
        else
            echo -e "${RED}FAILED${NC} (networks not equivalent)"
        fi
    done
    echo "----------------------------------"
done

# Print summary
echo "=================================="
echo -e "${YELLOW}Test Summary:${NC}"
echo "Total tests: $TOTAL_TESTS"
echo "Passed tests: $PASSED_TESTS"
echo "Failed tests: $((TOTAL_TESTS - PASSED_TESTS))"
if [ $PASSED_TESTS -eq $TOTAL_TESTS ]; then
    echo -e "${GREEN}All tests passed!${NC}"
    exit 0
else
    echo -e "${RED}Some tests failed.${NC}"
    exit 1
fi