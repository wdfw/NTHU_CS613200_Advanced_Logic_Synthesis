#pragma once 
#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
#include <fstream>
#include <math.h>

#include "../DataStructure/DataStructure.hpp"
#include "../Timer/Timer.hpp"

using namespace std ;
class FlowMap ;

typedef class FlowMap {
    int K ; 
    MapGraph graph ;
    Timer timer ;

    void TopologySort(const vector<Gate2*>& gates, vector<Gate2*>& buffer) ;
    bool LabelingPhase() ;

    bool PackLUTs(vector<Gate2*>& LUTs, vector<Gate2*>& POs) ;
    bool MappingPhase(vector<Gate2*>& LUTs) ;

    bool Postprocessing(vector<Gate2*>& LUTs) ;

    int CountLeveAndGateNum() ;
    bool ChangeCutGates(Gate2* LUTs, int n, bool expand) ;
    bool SimulatedAnnealing() ;


    bool GenerateBlif(vector<Gate2*>& LUTs, const string& outputBlifName) ;
    void GenerateSOP(vector<Gate2*>& inputs, Gate2* output, vector<string>& productTerms) ;
    int CountLevel(vector<Gate2*>& LUTs) ;
public:
    Table table ;
    FlowMap(const Table& table, int K, const Timer& timer) ;

    bool Solve(const string& outputBlifName) ;
} FlowMap ; 