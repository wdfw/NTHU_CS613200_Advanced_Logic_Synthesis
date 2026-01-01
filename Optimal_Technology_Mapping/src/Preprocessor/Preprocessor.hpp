#pragma once 
#include <iostream>
#include <unistd.h>
#include <fstream>

using namespace std ;

typedef class Preprocessor {
public:
    bool TransformBlifToAIGBlif(const string& inputBlifName, const string& outBlifName, bool optimize) ;
} Preprocessor ;