#include "FlowMap.hpp"

     
string IntToBin(int v, int k){
    string r ;
    for(int i=0; i<k; i++){
        r += to_string(v%2) ;
        v >>= 1 ;
    }
    // reverse(r.begin(), r.end()) ;
    return r ;
}

bool BooleanTest(Gate2* node, int input, map<int, int>& bitMap){
    if(bitMap.find(node->id)==bitMap.end()){
        int x = node->inLogic[0], y = node->inLogic[1], z = node->outLogic ;
        
    
        if(x==0) x = !BooleanTest(node->inputs[0], input, bitMap) ;
        else if(x==1) x = BooleanTest(node->inputs[0], input, bitMap) ;

        if(y==0) y = !BooleanTest(node->inputs[1], input, bitMap) ;
        else if(y==1) y = BooleanTest(node->inputs[1], input, bitMap) ;
        // cout << x << " " << y <<  "| " << z << "\n" ;
        if(z==0){
            if(x>=1 && y>=1) z = 0 ;
            else z = 1 ;
        }else if(z==1){
            if(x>=1 && y>=1) z = 1 ;
            else z = 0 ;
        }else{
            ErrorMSG("Wrong code in BooleanTest!!!") ;
        }
        // cout << node->name << " " << z << "\n" ; 
        return z ;
    }
    
    // cout << "P " << node->name << " " << ((input & (1<<bitMap[node->id]))!=0) << "\n" ; 

    return input & (1<<bitMap[node->id]) ;
}

void Union(set<Gate2*>& gates1, set<Gate2*>& gates2, set<Gate2*>& buffer){
    buffer.clear() ;
    for(auto& gate : gates2) buffer.insert(gate) ;
    for(auto& gate : gates1) buffer.insert(gate) ;
}
//--------------------  FlowMap Method  --------------------

FlowMap::FlowMap(const Table& table, int K, const Timer& timer){
    this->table = table ;
    this->K = K ; 
    this->timer = timer ;
}

void FlowMap::TopologySort(const vector<Gate2*>& gates, vector<Gate2*>& buffer){
    int N = gates.size() ;
    vector<int> processedCount(N, 0) ; 
    buffer.clear() ; for(auto& gate : gates) if(gate->inputs.size()==0) buffer.push_back(gate) ;
    // for(auto& gate : gates) cout << gate->name << " " << gate->inputs.size() << "|\n" ;
    
    for(int i=0; i<buffer.size(); i++){
        for(auto& output : buffer[i]->outputs){
            processedCount[ output->id ] ++ ;
            if(processedCount[ output->id ]==gates[ output->id ]->inputs.size()) buffer.push_back( gates[ output->id ] ) ;
            else if(processedCount[ output->id ]>gates[ output->id ]->inputs.size()) ErrorMSG("Wrong Code!!!") ;
        }
    }
    // if(N!=buffer.size()) ErrorMSG("Redundant gate exist!!!") ;
    // for(auto& it : buffer) cout << it->name << "\n" ;
}

int MaxLevel(vector<Gate2*>& gates){
    if(!gates.size()) return 0 ;
    int maxLevel = -MAX_NUM ; 
    for(auto& it : gates) maxLevel = max(maxLevel, it->label) ;
    return maxLevel ;
}

bool FlowMap::LabelingPhase(){
    int N = table.gates.size(), p ; //不包含起點
    vector<Gate2*> sortedGates ; //不包含起點
    Gate2* current ;
    Gate2* start = graph.nodes[N] ;  

 
    for(auto& pi : table.primaryInputs) pi->label = 0 ; start->label = 0 ; //!!!!!!!!

    TopologySort(table.gates, sortedGates) ;
    
    for(int i=table.primaryInputs.size(); i<N; i++){ //N
        current = sortedGates[i] ;
        // cout << current->name << "\n" ;
        graph.CreateGraphR(start, current) ; 

        p = max(1, MaxLevel(current->inputs)) ; // max level in Nt (subgraph from current - current)
        graph.CollapseNodes(start, current, p) ; //若Nt包含 K-fesiable  

        
    // if(current->name.size()){
    // cout << current->name << " --------------------------------\n" ;
    // graph.TEST_NodeSplitting(start, current) ;
    // graph.SS = 1 ;
    // }
        graph.NodeSplitting(start, current) ; 

    // if(current->name.size()){
    // cout << current->name << " --------------------------------\n" ;
    // graph.TEST_NodeSplitting(start, current) ;
    // graph.SS = 1 ;
    // }
    int flow = graph.MinCut(start, current, K) ;
    
        // if(current->name=="x"){
        // graph.SS = 0 ;
        // cout << current->name << " --------------------------------\n" ;
        // graph.TEST_NodeSplitting(start, current) ;
        // for(auto& it : graph.cutGates[current->id]) cout << it->name << " " ;
        // cout << current->name << " " << flow << " " << graph.cutGates[current->id].size() << "\n" ;
        // }
                    
        // for(auto& it : graph.cutGates[current->id]) cout << it->name << " " ;
        // cout << "\n" ;

        if(flow>K){
            current->label = p+1 ;
        }else{
             current->label = p ;   
        }
        
        for(auto& it : graph.edges) it.clear() ; 
        for(auto& it : graph.weights) it.clear() ; 
        // cout << current->name << " " << current->label << "\n" ;
        // cout << i << "\n" ;
    }
    // cout << "----------------------\n" ;
    // for(auto& gate : graph.nodes) cout << gate->name << " " << gate->label << "\n" ; 
    // for(auto& it : graph.nodes) cout << it->name << " " <<  graph.cutGates[it->id].size()  << "\n" ;

    return true ;
}

bool FlowMap::MappingPhase(vector<Gate2*>& LUTs){
    LUTs.clear() ;
    
    vector<Gate2*> mappingGate ;
    vector<Gate2*> gateStack ; 
    
    for(auto& gate : graph.nodes){
        if(gate->type==PO && gate->id<graph.N){
            gateStack.push_back(gate) ;
            LUTs.push_back(new Gate2(gate->name, gate->id, gate->type)) ;
        }
    }

    map<int, Gate2*> mappedLUTs ; for(auto& gate : LUTs) mappedLUTs[gate->id] = gate;
    Gate2* current ;
    int level = 0 ; 

    for(int i=0; i<gateStack.size(); i++){ 
        current = gateStack[i] ;
        // cout << current->name << ":\n" ;
        for(auto& intput : graph.cutGates[current->id]){
            // cout << intput->name << " " ; 
            if(mappedLUTs.find(intput->id)==mappedLUTs.end()){

                if(intput->type==PI) mappedLUTs[intput->id] = new Gate2(intput->name, intput->id, PI) ;
                else mappedLUTs[intput->id] = new Gate2(intput->name+"_LUT", intput->id) ;

                LUTs.push_back(mappedLUTs[intput->id]) ;
                gateStack.push_back(intput) ;
            }
            mappedLUTs[current->id]->inputs.push_back(mappedLUTs[intput->id]) ;
            mappedLUTs[intput->id]->outputs.push_back(mappedLUTs[current->id]) ;
        }
        // cout << "\n" ;
    }

    // cout << "# of LUTs: " <<  mappedLUTs.size() << "\n" ;
    // cout << "Level: " <<  level << "\n" ;
    // cout << "Score: " <<  level*mappedLUTs.size() << "\n" ;
    // // for(auto& it : mappedLUTs) cout << *it.second << "\n" ;

    return true ;
}

bool FlowMap::Postprocessing(vector<Gate2*>& LUTs){
    // for(auto& it : LUTs){
    //     cout << *it << "\n" ;
    //     for(auto& it2 :  graph.cutGates[it->id]) cout << it2->name << " " ;
    //     cout << "\n" ; 
    // }

    vector<Gate2*> newLUTs ; 
    vector<Gate2*> orderLUTs ; for(auto& LUT : LUTs) if(!LUT->outputs.size()) orderLUTs.push_back(LUT) ;
    map<int, int> accessCount ; for(auto& LUT :LUTs) accessCount[LUT->id] = LUT->outputs.size() ;
    
    for(int i=0; i<orderLUTs.size(); i++){
        for(auto& input : orderLUTs[i]->inputs){
            accessCount[input->id] -- ;
            if(accessCount[input->id]==0) orderLUTs.push_back(input) ;
        }
    }
    
    set<Gate2*> nodeInputs ; 
    set<Gate2*> coveredLUTs ;
    set<Gate2*> unionset ;
    set<Gate2*> inputSet ;
    vector<Gate2*> gateStack ;

    int bestCut, increasedCut, bestReduction, reduction ;
    Gate2* bestLUT, *current ;

    int changed =0 ; 
    for(auto& LUT : orderLUTs){
        
        if(coveredLUTs.find(LUT)!=coveredLUTs.end()) continue ;
        if(LUT->inputs.size()==1) continue ;
        // if(LUT->type==PO) continue ;
        nodeInputs.clear() ; for(auto& input : LUT->inputs) nodeInputs.insert(input) ;

        // cout << LUT->name << ":\n" ;
        do{
            gateStack.clear() ; for(auto& input : nodeInputs) gateStack.push_back(input) ;
            bestReduction = 0 ; bestCut = MAX_NUM ; bestLUT = nullptr ; 
            
            for(int i=0; i<gateStack.size(); i++){
                current = gateStack[i] ;

                if(current->inputs.size()==0) continue;
                if(current->type==PO) continue;
                
                nodeInputs.erase(current) ;
                inputSet.clear() ; for(auto& input : current->inputs) inputSet.insert(input) ;
                Union(nodeInputs, inputSet, unionset) ; 
                nodeInputs.insert(current) ;

                if(unionset.size()>K) continue ; 
                
                increasedCut = unionset.size() - nodeInputs.size() ;

                if(bestCut>increasedCut && current->outputs.size()==1){
                    bestCut = increasedCut ;
                    bestLUT = current ;
                }
            }
          
            
            if(bestCut<MAX_NUM ){
                // cout << LUT->name << " | " ;
                // cout << bestLUT->name << " \n" ;
                changed = true ;
                coveredLUTs.insert(bestLUT) ;
                nodeInputs.erase(bestLUT) ; 
                for(auto& it : bestLUT->inputs) nodeInputs.insert(it) ;
                // for(auto& it : nodeInputs) cout << it->name << " " ;
                // cout << "\n" ;
            }
        }while(bestCut<MAX_NUM) ;

        if(changed){
            LUT->inputs.clear() ; 
            for(auto& it : nodeInputs){
                LUT->inputs.push_back(it) ;
                bool f = true ;
                for(auto& output : it->outputs){
                    if(output==LUT){
                        f = false ; break; 
                    }
                }
                if(f) it->outputs.push_back(LUT) ;
            }
        }
    }

    Gate2* output, *input ;
    set<Gate2*> addedLUT ; 
    for(auto& it : LUTs){
        addedLUT.clear() ;
        for(int i=0; i<it->outputs.size(); i++){
            output = it->outputs[i] ;
            if(coveredLUTs.find(output)!=coveredLUTs.end()){
                swap(it->outputs[i], it->outputs.back()) ; it->outputs.pop_back() ;
                i-- ;
            }
        }
        
        if(coveredLUTs.find(it)==coveredLUTs.end()){
            newLUTs.push_back(it) ;
        }
    }

    LUTs = newLUTs ;
    // cout << LUTs.size() << " " << newLUTs.size() << "\n" ;
    // vector<Gate2*> inputs = graph.nodes[LUT->id]->inputs ;
    // vector<Gate2*> buffer ; 
    // for(auto& LUTInput : LUT->inputs){
        
    //     Union(inputs, LUTInput->inputs, buffer) ;
    //     if(buffer.size()>=K){

    //     }
    // }
    return true ;
}

int FlowMap::CountLeveAndGateNum(){
    vector<Gate2*> gateStack, nextGateStack ; 
    for(int i=0; i<graph.N; i++) if(graph.nodes[i]->type==PO) gateStack.push_back(graph.nodes[i]) ;

    Gate2* current ; 
    set<Gate2*> used ;  
    int level = 0, gateCount = gateStack.size() ;

    for(int i=0; gateStack.size(); i++){
        level = i ; 
        for(int j=0; j<gateStack.size(); j++){
            current = gateStack[j] ;
            // cout << current->name << " " ;
            for(auto& it : graph.cutGates[current->id]){
                if(used.find(it)==used.end() && it->type!=PI){
                    used.insert(it) ;
                    nextGateStack.push_back(it) ;
                    gateCount ++ ;
                }
            }
        }
    }

    return level*gateCount ;
}
bool FlowMap::ChangeCutGates(Gate2* gate, int n, bool expand){

    if(n>=graph.cutGates[gate->id].size()) return false ;
    if(graph.cutGates[gate->id][n]->type==PI || graph.cutGates[gate->id][n]->type==PO) return false ;
    
    if(expand){
        set<Gate2*> expandedCutGates ;
        for(auto& input : graph.cutGates[gate->id][n]->inputs) expandedCutGates.insert(input) ;
        for(auto& input : graph.cutGates[gate->id]) if(input!=graph.cutGates[gate->id][n]) expandedCutGates.insert(input) ;
        
        if(expandedCutGates.size()>K) return false ;

        graph.cutGates[gate->id].clear() ; for(auto& it : expandedCutGates) graph.cutGates[gate->id].push_back(it) ;
    }else{
        // set<Gate2*> collapsedCutGates ;
        // for(auto& input : graph.cutGates[LUT->id][n]->inputs) collapsedCutGates.insert(input) ;
        // for(auto& input : graph.cutGates[LUT->id]) if(input!=graph.cutGates[LUT->id][n]) collapsedCutGates.insert(input) ;
        // if(collapsedCutGates.size()>K) return false ;
    }
    
    return true ;
}

// bool FlowMap::SimulatedAnnealing(){

//     vector<vector<Gate2*>> bestCutGates = graph.cutGates ;
//     vector<vector<Gate2*>> prevCutGates = graph.cutGates ;

//     vector<Gate2*> LUTs ; MappingPhase(LUTs) ;

//     int count = 0, level = CountLevel(LUTs) ; for(auto& it : LUTs) if(it->type!=PI) count ++ ;
//     int reduction, bestScore = count*level, n ; //level*LUTs|

//     cout << "Original Score: " << level*count << "\n" ;

//     int uphillLimit = count*1 ;
//     double tempature = 100 ;
//     double rejectRatio = 0.95 ;
//     double timeLimitate = 10*CLOCKS_PER_SEC ;
//     double initialScore = bestScore ;
//     double currentScore = bestScore ;
//     double decayRatio = 0.9 ;
//     clock_t start = clock() ;
//     int totalCount , failCount, uphillCount ;
//     Gate2* randGate ;
//     do{
//         totalCount = 0, failCount = 0, uphillCount = 0 ;
        
//         do{
//             randGate = graph.nodes[rand()%graph.nodes.size()] ; if(! graph.cutGates[randGate->id].size()) continue;
//             n = rand() % graph.cutGates[randGate->id].size() ;
//             prevCutGates = graph.cutGates ;
//             if(!ChangeCutGates(randGate, n, true)) continue;

//             MappingPhase(LUTs) ;
//             count = 0 ; level = CountLevel(LUTs) ; for(auto& it : LUTs) if(it->type!=PI) count ++ ; 
            
//             totalCount ++ ; reduction = currentScore - level*count ;
             
//             // cout << tempature << " " << currentScore << " " << bestScore << " " << reduction << "\n" ;

//             if(reduction>0 || (double(rand()%10000)/10000 > exp(reduction/tempature))){
//                 if(reduction<=0) uphillCount ++ ;
//                 currentScore -= reduction ;
//                 if(currentScore<bestScore){
//                     bestScore = currentScore ;
//                     bestCutGates = graph.cutGates ;
//                 }
               

//             }else{  
//                 graph.cutGates = prevCutGates ;
//                 failCount ++ ;
//             }
//         }while(uphillCount <= uphillLimit && totalCount<=graph.N/5) ;

//         tempature *= decayRatio ;
//     }while(double(failCount)/double(totalCount) <= rejectRatio && tempature>1e-6 && clock() - start <= timeLimitate) ;


//     graph.cutGates = bestCutGates ; MappingPhase(LUTs) ; level = CountLevel(LUTs) ; count = 0 ; for(auto& it : LUTs) if(it->type!=PI) count ++ ;

//     cout << "New Score: " << level*count << "\n" ;

//     return true ;
// }

void FlowMap::GenerateSOP(vector<Gate2*>& inputs, Gate2* output, vector<string>& productTerms){
    // cout << *output << "\n" ; 
    productTerms.clear() ;

    map<int, int> bitMap ; for(auto& input : inputs) bitMap[input->id] = bitMap.size() ;
    long long bitVector = 0 ; 
    // cout << output->name << "\n" ;
    for(int i=0; i<(1<<inputs.size()); i++){
        if(BooleanTest(output, i, bitMap)){
            productTerms.push_back(IntToBin(i, inputs.size()) ) ;
            // cout << IntToBin(i, inputs.size()) << "\n" ;
        }
    }
    // cout << "\n" ;
    // cout << "\n" ;

}

int FlowMap::CountLevel(vector<Gate2*>& LUTs){
    vector<vector<Gate2*>> gateStack(1) ; for(auto& LUT : LUTs) if(LUT->inputs.size()==0) gateStack.back().push_back(LUT) ;
    map<int, int> acceccCount ; for(auto& LUT : LUTs) acceccCount[LUT->id] = 0 ;
    Gate2* current ;
    for(int i=0; i<gateStack.size(); i++){
        gateStack.push_back(vector<Gate2*>()) ;
        for(int j=0; j<gateStack[i].size(); j++){
            current = gateStack[i][j] ;
            // cout << *current << "\n" ;

            for(auto& output : current->outputs){
                acceccCount[output->id] ++ ;
                if(acceccCount[output->id]==output->inputs.size()) gateStack.back().push_back(output) ;
                else if(acceccCount[output->id]>output->inputs.size()) ErrorMSG("") ;
            }
        }  
        // cout << "\n" ;
        if(!gateStack.back().size()) gateStack.pop_back() ;
    }

    return gateStack.size()-1 ; 
}

bool FlowMap::GenerateBlif(vector<Gate2*>& LUTs, const string& outputBlifName){
    ofstream outputBlif(outputBlifName) ; 
    Gate2* LUT ;

    cout << "輸出檔案: " << outputBlifName << "\n" ;
    outputBlif << ".model result\n" ;
    outputBlif << ".inputs " ; for(auto& gate : table.primaryInputs) outputBlif << gate->name << " " ; outputBlif << "\n" ;
    outputBlif << ".outputs " ; for(auto& gate : table.primaryOutput) outputBlif << gate->name << " " ; outputBlif << "\n" ;

    vector<string> productTerms ;

    int LUTCount = 0, level = CountLevel(LUTs) ;
    for(int i=0; i<LUTs.size(); i++){
        LUT = LUTs[i] ;
        if(LUT->inputs.size()){
            outputBlif << ".names " ; for(auto& input : LUT->inputs) outputBlif << input->name << " " ; outputBlif << LUT->name  << "\n" ;

            vector<Gate2*> inputs ; for(auto& input : LUT->inputs) inputs.push_back(graph.nodes[input->id]) ;

            GenerateSOP(inputs, graph.nodes[LUT->id], productTerms) ;
            if(productTerms.size()){
                for(auto& productTerm : productTerms) outputBlif << productTerm << " " << 1 << "\n" ;
            }else{
                for(int q=0; q<inputs.size(); q++) outputBlif << "-" ; outputBlif << " 0" << "\n" ;
            }
            LUTCount++ ;
        }else if(graph.nodes[LUT->id]->type!=PI){

            outputBlif << ".names " ; outputBlif << LUT->name  << "\n" ;

            outputBlif << graph.nodes[LUT->id]->outLogic << "\n" ;
            LUTCount++ ;
        }
    }
    
    cout << "# of LUTs: " << LUTCount << "\n" ;
    cout << "Level: " <<  level << "\n" ;
    cout << "Score: " <<  level*LUTCount << "\n" ;
    
    // cout << "Score: " <<  CountLeveAndGateNum() << "\n" ;
    // for(auto& it : mappedLUTs) cout << *it.second << "\n" ;
    outputBlif.close() ;
    return true ;
}

bool FlowMap::Solve(const string& outputBlifName){
    int N = table.gates.size() ;
    vector<Gate2*> gates = table.gates ; gates.push_back(new Gate2("S", N, START)) ;
    vector<Gate2*> LUTs ;
    graph = MapGraph(table.gates.size()+1, gates) ;
    if(!LabelingPhase()) return false ;

    // if(!SimulatedAnnealing()) return false ;

    if(!MappingPhase(LUTs)) return false ;
    if(!Postprocessing(LUTs)) return false ;
    
    if(!GenerateBlif(LUTs, outputBlifName)) return false ;

    return true ;
}

//--------------------  FlowMap End     --------------------
