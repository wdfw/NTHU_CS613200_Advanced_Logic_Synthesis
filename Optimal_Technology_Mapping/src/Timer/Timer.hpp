#pragma once 
#include <time.h>
#include <iostream>

using namespace std ;

typedef class Timer{
private:
    clock_t start = 0, stamp = 0, limit = 0 ;
public:
    static const clock_t CPS = CLOCKS_PER_SEC ;

    Timer() {} ;
    Timer(clock_t limit) : limit(limit) {} ;

    bool SetTimeLimit(clock_t limit) ;
    bool Start() ;
    bool isTimeOut() ;
    clock_t ExecutionTime() ;
    double ExecutionTimeSec() ;
    
    friend ostream& operator<<(ostream& os, Timer& timer) ;
} Timer ;

