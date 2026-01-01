#include "Parser.hpp"


void Strip(string& str, char c=' '){
    int l = str.find_first_not_of(c), r = str.find_last_not_of(c) ; 
    if(l==string::npos) str = " " ;
    else str = str.substr(l, r-l+1) ;
}

void GetMultipleLines(ifstream& fp, string& buffer){
    string line ;
    bool f = true ;
    buffer.clear() ;

    while(f && !fp.eof()){
        getline(fp, line) ; Strip(line) ;
        if(line.find_last_of('\\')==line.size()-1){
            f = true ;
            line.back() = ' ' ; 
        }else f = false ;
        buffer += line ;
    }
}

//--------------------  Parser Method   --------------------

bool Parser::Parse(const string& inputBlifName, Table& table) const {
    ifstream inputBlif ; inputBlif.open(inputBlifName) ;
    string line, foo, name, name2 ;
    stringstream ss ;
    vector<string> names ;
    string logicString ;
    PII inLogic ;
    int outLogic ;
    vector<Gate2*> inputs ;

    int id ;
    if(!inputBlif.is_open()) return false ;

    table.Gate2Id.clear() ; table.Id2Gate.clear() ;
    table.primaryInputs.clear() ; table.primaryOutput.clear() ;
    table.edges.clear() ; table.gates.clear() ;     

    int o = 0 ;
    while(!inputBlif.eof()){
        GetMultipleLines(inputBlif, line) ; ss.clear() ; 

        if(line.find("#")==0) continue;
        else if(line.find(".model")==0){
            ss << line ; ss >> foo >> table.model ;
        }else if(line.find(".inputs")==0){
            ss << line ;  ss >> foo ; while(ss>>name) table.AddNewGate(name, PI) ;
        }else if(line.find(".outputs")==0){
            ss << line ; ss >> foo ; while(ss>>name) table.AddNewGate(name, PO) ;
        }else if(line.find(".names")==0){
            ss << line ; ss >> foo ;

            inputs.clear() ; 
            names.clear() ;
            while(ss>>name) names.push_back(name) ;

            for(int i=0; i<names.size(); i++) table.AddNewGate(names[i], IM) ;
            for(int i=0; i<names.size()-1; i++) inputs.push_back(table.gates[ table.Gate2Id[names[i]] ]) ;
            
            for(int i=0; i<names.size()-1; i++){
                table.gates[ table.Gate2Id[names.back()] ]->inputs.push_back(inputs[i]) ; 
                inputs[i]->outputs.push_back( table.gates[ table.Gate2Id[names.back()] ] ) ;
            }

            if(ss >> foo) ErrorMSG("Invalid node in AIG: " + foo) ;        
        }else if(line.find("0")!=string::npos || line.find("1")!=string::npos || line.find("-")!=string::npos){
            outLogic = 2 ;
            ss << line ; ss >> logicString >> outLogic ; if(logicString.size()>2) ErrorMSG("It's not AIG!!!") ;
            if(outLogic==2){
                outLogic = logicString[0] - '0' ;
                inLogic[0] = 2 ;
                inLogic[1] = 2 ;
            }else{
                inLogic[0] = logicString[0] - '0' ; 
                inLogic[1] = (logicString.size()==2) ? logicString[1] - '0' : 2 ;
            }
            
            table.gates[ table.Gate2Id[name] ]->inLogic = inLogic ;
            table.gates[ table.Gate2Id[name] ]->outLogic = outLogic ;
        }else if(line.find(".end")==0){ 
            for(auto& gate : table.gates){
                if(gate->type==PI) table.primaryInputs.push_back(gate) ;
                else if(gate->type==PO) table.primaryOutput.push_back(gate) ;

                table.edges.resize(table.gates.size()) ;
                for(auto& output : gate->outputs){
                    table.edges[gate->id].push_back(output) ;
                }
            }
            cout << "# of PIs: " << table.primaryInputs.size() << "\n" ;
            cout << "# of POs: " << table.primaryOutput.size() << "\n" ;
            cout << "# of Nodes: " << table.gates.size()  << "\n" ;
            break ;
        }
    }

    return true ;
}

//--------------------  Parser End      --------------------
