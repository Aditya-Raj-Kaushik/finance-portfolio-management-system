#include "Fundamentals.h"
Fundamentals::Fundamentals(){
    peratio = 0;
    pbratio = 0;
    debt_to_equity = 0;
    roe = 0;
    Cagr_3y = 0;
}
        

Fundamentals::Fundamentals(float peratio,float pbratio,float debt_to_equity,float roe,float Cagr_3y){
    this->peratio = peratio;
    this->pbratio = pbratio;
    this->debt_to_equity = debt_to_equity;
    this->roe = roe;
    this->Cagr_3y = Cagr_3y;
}
        
Fundamentals::~Fundamentals(){

}

float Fundamentals::get_peratio(){
    return peratio;
}
        
float Fundamentals::get_pbratio(){
    return pbratio;
}
        
float Fundamentals::get_debt_to_equity(){
    return debt_to_equity;
}
        
float Fundamentals::get_roe(){
    return roe;
}
        
float Fundamentals::get_Cagr_3y(){
    return Cagr_3y;
}