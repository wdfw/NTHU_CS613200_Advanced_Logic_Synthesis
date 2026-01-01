#include "Parser/Parser.hpp"
#include "Timer/Timer.hpp"
#include "Preprocessor/Preprocessor.hpp"
#include "DataStructure/DataStructure.hpp"
#include "FlowMap/FlowMap.hpp"

#include <iostream>
#include <fstream>
#include <fstream>
#define TIME_LIMIT_SEC 10
#define PREPROCESSING_BLIF ".temp.blif"

using namespace std ;

void ErrorMsg(const string & msg){
    throw msg ;
}

void Input_Format_Error(){
    cout << "用法: ./_map -k <LUT大小> <輸入文件.blif> <輸出文件.blif>" << "\n" ;
}

void Input_File_Error(const string& fileName){
    cout << "無法開啟檔案 " << fileName << "\n" ;
}

void Input_K_Error(){
    cout << "錯誤: K值應該在 2-10 之間" << "\n" ;
}

int main(int argc, char* argv[]){
    Timer timer(TIME_LIMIT_SEC*CLOCKS_PER_SEC) ; timer.Start() ;
    Preprocessor preprocessor ; 


    string inputBlifName = "$", outputBlifName = "$" ;
    int K = 0 ;

    Parser parser ;
    Table table ;
    
    if(argc<4) Input_Format_Error() ;
    else {
        for(int i=1; i<argc; i++){
            if(i==1 && string(argv[i])!="-k"){
                Input_Format_Error() ; return 0 ;
            }else if(i==2){
                K = stoi(string(argv[i])) ;
                if(K<2 || K>10){
                    Input_K_Error() ; return 0 ;
                }
            }else if(i==3){
                inputBlifName = string(argv[i]) ;
            }else if(i==4){
                outputBlifName = string(argv[i]) ;
            }
        }
    }
    
    if(!preprocessor.TransformBlifToAIGBlif(inputBlifName, PREPROCESSING_BLIF, true)){
        if(!preprocessor.TransformBlifToAIGBlif(inputBlifName, PREPROCESSING_BLIF, false)){
            Input_File_Error(inputBlifName) ; return 0 ;
        }
    }

    if(!parser.Parse(PREPROCESSING_BLIF, table)){
        Input_File_Error(PREPROCESSING_BLIF) ; return 0 ;
    }

    FlowMap solver(table, K, timer) ;

    solver.Solve(outputBlifName) ;
    remove(PREPROCESSING_BLIF) ;
    remove("abc.history") ;
    
    cout << "Execution time: " << timer.ExecutionTimeSec() << " sec\n" ;
    return 0 ;
}

//./_map -k 4 ./public_cases/10aoi_9symml.blif wdfw.blif
// make allExe CASE=10aoi_z4ml.blif