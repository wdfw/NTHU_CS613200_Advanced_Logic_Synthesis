#pragma once 
#include <vector>
#include <set>
#include <map>
#include <fstream>
#include <sstream>
#include <iostream>
#include "../DataStructure/DataStructure.hpp"


using namespace std ;

typedef class Parser{
public:
    bool Parse(const string& inputBlifName, Table& table) const ;
} Parser ;

