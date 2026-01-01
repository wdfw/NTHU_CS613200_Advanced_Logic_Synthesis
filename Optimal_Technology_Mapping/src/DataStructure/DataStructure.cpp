#include "DataStructure.hpp"

void ErrorMSG(const string& msg){
    cout << msg << "\n" ;
    throw "" ;
}

ostream& operator<<(ostream& os, const GateType& type){
    switch (type){
        case NON:
            os << "Non" ;
            break ;
        case PI:
            os << "PI" ;
            break;
        case PO:
            os << "PO" ;
            break;
        case IM:
            os << "IM" ;
            break;
        case START:
            os << "S" ;
            break;
        case TARGET:
            os << "T" ;
            break;
        default:
            ErrorMSG("Invalid gate type: " + to_string(type)) ;
            break;
    }
    return os ;
}

//--------------------  PII Method   --------------------

int& PII::operator [](int index){
    if(index==0) return first ;
    else if(index!=1) ErrorMSG("Invalid index " + to_string(index) + " in PII.") ;
    return second ;
}

int PII::operator [](int index) const {
    if(index==0) return first ;
    else if(index!=1) ErrorMSG("Invalid index " + to_string(index) + " in PII.") ;
    return second ;
}

ostream& operator<<(ostream& os, const PII& pii){
    os << "(" << pii.first << "," << pii.second << ")" ;
    return os ;
}

//--------------------  PII End     --------------------


//--------------------  Gate2 Method   --------------------
Gate2::Gate2(const string& name, const int& id, const GateType& type, const PII& inLogic, const int& outLogic, const int& label, const vector<Gate2*>& inputs, const vector<Gate2*>& outputs){
    this->name = name ;
    this->id = id ;
    this->type = type ;
    this->inLogic = inLogic ;
    this->outLogic = outLogic ;
    this->label = label ;
    this->inputs = inputs ;
    this->outputs = outputs ;
}

ostream& operator<<(ostream& os, const Gate2& gate){
    os << "[" << gate.name << ", " << gate.type << ", " << gate.inLogic << ", " << gate.outLogic ;
    if(DEBUG){
        os << " (" ;
        for(auto& cell : gate.inputs) os << cell->name << ", " ;
        os << ") (" ;
        for(auto& cell : gate.outputs) os << cell->name << ", " ;
        os << ") " ;
    }
    os << "]" ;
    return os ;
}
//--------------------  Gate2 End      --------------------

//--------------------  Table Method      --------------------

bool Table::AddNewGate(const string& name, const GateType& type, const bool& check){
    int id = Gate2Id.size() ; 

    if(Gate2Id.find(name)!=Gate2Id.end()){
        if(check) ErrorMSG("Redeclare gate: " + name) ;
        else return false ;
    }

    Gate2Id[name] = id ; Id2Gate.push_back(name) ;
    gates.push_back(new Gate2(name, id, type)) ;
    return true ;
}
//--------------------  Table End      --------------------


//--------------------  MapGraph Method        --------------------
void MapGraph::TEST_CreateGraphR(Gate2* start, Gate2* targat){
    vector<Gate2*> gateStack = {start}, nextGateStack ;
    vector<vector<Gate2*>> gateLevel = {{start}} ;
    vector<int> nodeCounts(N, 0) ;

    Gate2* current ;
    
    for(int level=0; gateStack.size(); level++){
        gateLevel.push_back(vector<Gate2*>()) ;
        cout << "Level " << level << ": \n" ;
        for(int i=0; i<gateStack.size(); i++){
            
            current = gateStack[i] ; gateLevel.back().push_back(current) ; current->label = level ;
            // cout << current->name << " " ;
            for(auto& output : edges[ current->id ]){
                nodeCounts[ output->id ] ++ ;
                if(nodeCounts[ output->id ] == inputCounts[ output->id ]) nextGateStack.push_back(output) ; 
                else if(nodeCounts[ output->id ] > inputCounts[ output->id ]) ErrorMSG("Wrong code in node count!!!") ;
            }
  
        }
        gateStack = nextGateStack ;
        nextGateStack.clear() ;
        // cout << "\n" ;
    }
}

void MapGraph::TEST_CollapseNodes(Gate2* start, Gate2* targat){
    vector<Gate2*> gateStack = {start}, nextGateStack ;
    vector<vector<Gate2*>> gateLevel = {{start}} ;
    vector<int> nodeCounts(N, 0) ;

    Gate2* current ;
    
    for(int level=0; gateStack.size(); level++){
        gateLevel.push_back(vector<Gate2*>()) ;
        cout << "Level " << level << ": \n" ;
        for(int i=0; i<gateStack.size(); i++){
            
            current = gateStack[i] ; gateLevel.back().push_back(current) ;
            cout << current->name << " " ;
            for(auto& output : edges[ current->id ]){
                nodeCounts[ output->id ] ++ ;
                if(nodeCounts[ output->id ] >= inputCounts[ output->id ]) nextGateStack.push_back(output) ; 
                else if(nodeCounts[ output->id ] > inputCounts[ output->id ]) ErrorMSG("Wrong code in node count!!!") ;

            }
  
        }
        gateStack = nextGateStack ;
        nextGateStack.clear() ;
        cout << "\n" ;
    }

    for(auto& node : nodes){
        cout << node->name << ": " ;
        for(auto& output : edges[node->id]){
            cout << output->name << " " ;
        }
        cout << "\n" ;
    }
}

void MapGraph::TEST_NodeSplitting(Gate2* start, Gate2* targat){
    for(auto& node : nodes){
        if(!edges[node->id].size()) continue;
        cout << node->name <<" " << node->label << ": " ;
        // for(auto& input : node->inputs) cout << input->name << " " ;
        for(int i=0; i<edges[node->id].size(); i++){
            cout << "(" << edges[node->id][i]->name << " " << weights[node->id][i] << "|" << edges[node->id][i]->label <<  ")" << " " ;
        }
      
        cout << "\n" ;
    }
}

void MapGraph::SetNodeLabel(string name, int label){
    for(auto& node : nodes){
        if(node->name==name) node->label = label ;
    }
}

MapGraph::MapGraph(int N, vector<Gate2*>& gates){
    this->N = N ;
    nodes.resize(2*N) ; 
    for(auto& gate : gates){
        nodes[gate->id] = gate ;
        nodes[gate->id+N] = new Gate2(gate->name+"$", gate->id+N, gate->type) ; 
    }

    edges.resize(2*N) ; weights.resize(2*N) ; cutGates.resize(2*N) ;
    inputCounts.resize(2*N) ; clusters.resize(N) ;
    
}

void MapGraph::CreateGraphR(Gate2* start, Gate2* targat){
    vector<Gate2*> gateStack = {targat} ; 
    set<int> used = {targat->id};
    Gate2* current, *nextNode ; 

    edges[ start->id ].clear() ; weights[ start->id ].push_back(0) ;
    for(int i=0; i<gateStack.size(); i++){
        current = gateStack[i] ; if(current==start) ErrorMSG("Start must be dummy node.") ;
        
        if(current->inputs.size()){ // for IMs & POs
            inputCounts[current->id] = current->inputs.size() ;
            for(auto& input : current->inputs){
                if(used.find(input->id)==used.end()){
                    used.insert(input->id) ;
                    gateStack.push_back(input) ;
                    edges[ input->id ].clear() ; weights[ input->id ].clear() ;
                }
                edges[ input->id ].push_back(current) ; weights[ input->id ].push_back(0) ;
            }
        }else{ // for PIs 
            inputCounts[current->id] = 1 ;
            edges[ start->id ].push_back(current) ; weights[ start->id ].push_back(0) ;
        }
    }
    // TEST_NodeSplitting(start, targat) ;
}

void MapGraph::CollapseNodes(Gate2* start, Gate2* targat, int p){ //對於所有subgraph的nodes(BFS找), 如果有>=p的node 則全部連到target
    vector<Gate2*> gateStack = {start} ;
    set<int> used = {targat->id};
    Gate2* current, *output ;
    bool addTarget ;

    for(int i=0; i<gateStack.size(); i++){
        current = gateStack[i] ; addTarget = false ;

        for(int j=0; j<edges[current->id].size(); j++){
            output = edges[current->id][j] ;
            
            if(used.find(output->id) == used.end()){
                used.insert(output->id) ;
                gateStack.push_back(output) ;
            }
            if(output->label>=p){
                swap(edges[current->id][j], edges[current->id].back()) ; edges[current->id].pop_back() ;
                swap(weights[current->id][j], weights[current->id].back()) ; weights[current->id].pop_back() ;
                j -- ; addTarget = true ;
            }
        }

        if(addTarget){
            edges[current->id].push_back(targat) ; weights[current->id].push_back(0) ;
        }
        
    }

    for(int i=0; i<gateStack.size(); i++){
        current = gateStack[i] ; 
        if(current->label>=p && current!=targat) edges[current->id].clear() ;
    }
     
    // TEST_CollapseNodes(start, targat) ;
}

void MapGraph::NodeSplitting(Gate2* start, Gate2* targat){ // gate.id + N = dummy_gate.id

    vector<Gate2*> gateStack = {start} ;
    set<int> used = {start->id};
    Gate2* current, *output ;
    for(int i=0; i<gateStack.size(); i++){
        current = gateStack[i] ; 
        for(int j=0; j<edges[current->id].size(); j++){
            output = edges[current->id][j] ; 
            if(used.find(output->id) == used.end()){
                used.insert(output->id) ;
                gateStack.push_back(output) ;
            }
        }
        if(current==start){
            weights[current->id].resize(edges[current->id].size()) ; fill(weights[current->id].begin(), weights[current->id].end(), MAX_NUM) ;
        }else if(current==targat){
        
        }else{
            edges[current->id+N] = edges[current->id] ;
            weights[current->id+N].resize(edges[current->id+N].size()) ; fill(weights[current->id+N].begin(), weights[current->id+N].end(), MAX_NUM) ;

            edges[current->id].clear() ; edges[current->id].push_back(nodes[current->id+N]) ;
            weights[current->id].clear() ; weights[current->id].push_back(1) ;
        }
    }

    for(int i=0, c=gateStack.size(); i<c; i++) gateStack.push_back( nodes[gateStack[i]->id+N] ) ;
    vector<int> stateCount(gateStack.size(), 0) ; for(int i=0; i<gateStack.size(); i++) stateCount[i] = edges[gateStack[i]->id].size() ;
    
    for(int i=0; i<gateStack.size(); i++){
        current = gateStack[i] ; 
        for(int j=0; j<stateCount[i]; j++){
            output = edges[current->id][j] ; 
            edges[output->id].push_back(current) ; weights[output->id].push_back(0) ;
        }
    }
    // TEST_NodeSplitting(start, targat) ;
}


int MapGraph::MinCut(Gate2* start, Gate2* targat, int K){
    // vector<pair<Gate2*, Gate2*>>
    map<int, vector<int>> paths ; //node, (prev, prevEdge, weight)
    set<int> passed ;
    vector<Gate2*> gateStack ;
    Gate2* current, *output ;
    bool changed ;
    int flow, totalFlow = 0 ;
    // cout << targat->name << "\n" ;

    do{
        passed.clear() ; gateStack.clear() ; paths.clear() ;
        passed.insert(start->id) ; gateStack.push_back(start) ;  paths[start->id] = {-1, -1, MAX_NUM} ;
        
        for(int i=0; i<gateStack.size(); i++){
            current = gateStack[i] ;
            // if(SS) cout << current->name << " " << gateStack.size() << ": " ;

            for(int j=0; j<edges[current->id].size(); j++){
                output = edges[current->id][j] ;

                // if(SS) cout << output->name << " " << weights[current->id][j] << " " <<  (passed.find(output->id)==passed.end()) << ") " ;

                if(passed.find(output->id)==passed.end()){ //!!!!!!!!!!!
                    if(weights[current->id][j]>0){
                        gateStack.push_back(output) ;
                        passed.insert(output->id) ;
                    }
                }
                
                if(paths.find(output->id)==paths.end()) paths[output->id] = {current->id, j, 0} ;

                int r = min(weights[current->id][j], paths[current->id][2]) ;  
                // cout << weights[current->id][j] << "\n" ;
                if(r>paths[output->id][2]){
                    paths[output->id] = {current->id, j, r} ;
                    
                }
            }
            // if(SS)cout << "\n" ;
        }
        // // if(SS){

        //     for(auto& it : paths){
        //         if(it.first==start->id){
        //             cout << "S: (" ;
        //             cout << it.second[1] << " " << it.second[2] ;
        //             cout << ")\n" ;
        //         }else{
        //             cout << nodes[it.first]->name << ": (" ;
        //             cout << nodes[it.second[0]]->name << " " << it.second[1] << " " << it.second[2] ;
        //             cout << ")\n" ;
        //         }
        //     }
        //     cout << "!!!!!!!!!\n" ;
        // }

        if(paths.find(targat->id)==paths.end() || !paths[targat->id][2] ) break ;

        totalFlow += paths[targat->id][2] ;
        flow = paths[targat->id][2] ;
        current = nodes[targat->id] ;
        // if(SS) cout << paths.size() << " " << flow << "\n" ;
        while(current!=start){
            // weights
            // // if(SS) cout << current->name << "| " ;
            
            weights[ paths[current->id][0] ][ paths[current->id][1] ] -= flow ;

            for(int i=0; i<edges[ current->id ].size(); i++){
                if( edges[ current->id ][i]->id==paths[current->id][0] ){
                    weights[ current->id ][i] += flow ;
                }
            }
            
            // weights[ current->id ][ paths[current->id][1] ] -= flow ;
            // paths[current->id][1] ;
            current = nodes[paths[current->id][0]] ;
        }
        //  // if(SS) cout <<  current->name << "\n" ;
        // cout << current->name << "\n" ;

        // TEST_NodeSplitting(start, targat) ;
        // cout << "-----------------\n" ;
        // break ;
        // if(SS)cout << "\n\n\n" ;

    }while(true) ;


    passed.clear() ; passed.insert(start->id) ; 
    gateStack.clear() ;  gateStack.push_back(start) ;

    for(int i=0; i<gateStack.size(); i++){
        current = gateStack[i] ;
        for(int j=0; j<edges[current->id].size(); j++){
            output = edges[current->id][j] ;
            if(passed.find(output->id)==passed.end() && weights[current->id][j]>0){
                gateStack.push_back(output) ;
                passed.insert(output->id) ;
            }
        }
    }
    // if(SS){
        // for(auto& it : gateStack) cout << it->name << " " ; cout << "\n\n" ;
    // }
    
    set<int> used ;
    cutGates[targat->id].clear() ; 
    if(totalFlow>K){
        for(auto& gate : targat->inputs){ 
            cutGates[targat->id].push_back(gate) ;
        }
    }else{
        for(auto& gate : nodes){ // A -> A' (A is cut set)
            for(auto& output : edges[gate->id]){
                if(passed.find(gate->id)!=passed.end() && passed.find(output->id)==passed.end() && used.find(gate->id)==used.end() && (output->id - gate->id == N )){ //!!!!!!!!!!!!!!!!
                    
                    // if(SS) cout << gate->name << " " << output->name << "\n" ;
                    used.insert(gate->id) ;
                    cutGates[targat->id].push_back(gate) ;
                }
            }
        }

        // for(auto& gate :  cutGates[targat->id]) cout << gate->name << " " ;
        // cout <<  "|" << targat->name << " "  << flow << " " << cutGates[targat->id].size() << "\n" ;

    }


    // cout << targat->name << ": " ;
    // for(auto& gate : cutGates[targat->id]) cout << gate->name << " " ;
    // cout << "\n" ;
    return totalFlow ;
}

//--------------------  MapGraph End           --------------------

