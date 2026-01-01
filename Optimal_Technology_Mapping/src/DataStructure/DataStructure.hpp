#pragma once 
#include <iostream>
#include <vector>
#include <set>
#include <map>

#define DEBUG 1
#define MAX_NUM 999999999

using namespace std ;

typedef enum GateType{
    NON, 
    PI, 
    PO, 
    IM,
    START,
    TARGET
} GateType ;

class PII ;
class Gate2 ;
class Table ;
class Graph ;

ostream& operator<<(ostream& os, const PII& pii) ;
ostream& operator<<(ostream& os, const GateType& type) ;
ostream& operator<<(ostream& os, const Gate2& gate) ;

void ErrorMSG(const string& msg) ;

typedef class PII : public pair<int, int> {
public:
    using pair<int,int>::pair ;
    int& operator [](int index) ;
    int  operator [](int index) const;
} PII ; 

typedef class Gate2{
public:
    string name ;
    int id, label ;
    GateType type ;
    
    
    PII inLogic ;
    int outLogic ;

    vector<Gate2*> inputs ;
    vector<Gate2*> outputs ;

    Gate2(  const string& name="$", const int& id=-1, const GateType& type=NON, const PII& inLogic=PII(2,2), const int& outLogic=1, const int& label=-1, 
            const vector<Gate2*>& inputs=vector<Gate2*>(), const vector<Gate2*>& outputs=vector<Gate2*>()) ;
} Gate ;

typedef class Table{
public:
    bool AddNewGate(const string& name, const GateType& type=NON, const bool& check=false) ;
    string model = "$" ; 
    map<string, int> Gate2Id ;
    vector<string> Id2Gate ;

    vector<Gate2*> gates ;
    vector<vector<Gate2*>> edges ;
    vector<Gate*> primaryInputs ;
    vector<Gate*> primaryOutput ;
} Table ;

typedef class MapGraph{
private:
public:

    int N = 0 ;
    int SS = 0 ;
    void TEST_CreateGraphR(Gate2* start, Gate2* targat) ;
    void TEST_CollapseNodes(Gate2* start, Gate2* targat) ;
    void TEST_NodeSplitting(Gate2* start, Gate2* targat) ;

    bool  MinCutDFS(Gate2* start, Gate2* targat, Gate2* current, vector<Gate2*>& paths, set<int>& used) ; // implement min cut algorithm by DFS 

    vector<Gate2*> nodes ;
    vector<vector<Gate2*>> edges ;
    vector<vector<int>> weights ;
    vector<vector<Gate2*>> cutGates ;
    vector<Gate2*> clusters ;

    vector<int> inputCounts ;

    void SetNodeLabel(string name, int label) ;

    int CountLeveAndGateNum() ;
    MapGraph(int N, vector<Gate2*>& gates) ;
    MapGraph() {} ;

    void CreateGraphR(Gate2* start, Gate2* targat) ;
    void CollapseNodes(Gate2* start, Gate2* targat, int p) ;
    void NodeSplitting(Gate2* start, Gate2* targat) ;
    int  MinCut(Gate2* start, Gate2* targat, int K) ;
} MapGraph ;

