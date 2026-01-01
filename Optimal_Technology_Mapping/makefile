FLAGS=-Ofast -std=c++17
CASE=10aoi_alu4.blif
OUTPUT=./bin/map
#10aoi_C1355.blif
#10aoi_k2.blif
K=6
TIME=60

all:
	g++ -o $(OUTPUT) $(FLAGS) ./src/main.cpp ./src/Parser/Parser.cpp ./src/Timer/Timer.cpp ./src/Preprocessor/Preprocessor.cpp ./src/DataStructure/DataStructure.cpp ./src/FlowMap/FlowMap.cpp -O3

exe:
	./map -k $(K) ./public_cases/$(CASE) ./output/$(CASE) 

allExe: all
	./map -k $(K) ./public_cases/$(CASE) ./output/$(CASE)

grading:
	./tar.sh 113062701
	mv 113062701.tar.gz  ../grading/

clean :
	rm map
	rm .temp.blif


cleanAll :
	rm map
	rm .temp.blif
	rm ./output/*
	rm ./logs//*