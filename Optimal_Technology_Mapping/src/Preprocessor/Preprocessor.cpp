#include "Preprocessor.hpp"

//--------------------  Preprocessor Method     --------------------

bool Preprocessor::TransformBlifToAIGBlif(const string& inputBlifName, const string& outBlifName, bool optimize){
    string transformCommand = optimize ? "balance; rewrite ; refactor; balance; rewrite; rewrite -z; balance; refactor -z ; rewrite -z; balance ;" : "strash ;" ;
    string abcCommands =  "echo \"read_blif " + inputBlifName + "; " + transformCommand + transformCommand + " write_blif " + outBlifName + "\" | ./external/abc >> /dev/null " ;
    //  balance; rewrite ; refactor; balance; rewrite; rewrite -z; balance; refactor -z ; rewrite -z; balance
    
    cout << "將BLIF轉換成AIG...\n" ;
    ifstream inputBlif ; inputBlif.open(inputBlifName) ; 
    if(!inputBlif.is_open()) return false ;
    return !system(abcCommands.c_str()) ;
}

//--------------------  Preprocessor End        --------------------

