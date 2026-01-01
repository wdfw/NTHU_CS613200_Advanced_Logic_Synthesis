#include "Timer.hpp"

//--------------------  Timer Method   --------------------

bool Timer::SetTimeLimit(clock_t limit){
    limit = limit ;
    return true ;
}

bool Timer::Start(){
    start = clock() ;
    return true ; 
}

bool Timer::isTimeOut(){
    stamp = clock() ;
    return stamp-start >= limit ;
}

clock_t Timer::ExecutionTime(){
    stamp = clock() ;
    return stamp-start ;
}

double Timer::ExecutionTimeSec(){
    stamp = clock() ;
    return double(stamp-start)/CPS ;
}

ostream& operator<<(ostream& os, Timer& timer){
    timer.stamp = clock() ;
    os << max(0.0, double(timer.limit - timer.stamp + timer.start))/timer.CPS ;
    return os ; 
}
//--------------------  Timer End      --------------------
