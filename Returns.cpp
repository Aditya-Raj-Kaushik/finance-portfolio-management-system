#include "Returns.h"
#include<iostream>
using namespace std;

Returns::Returns(){
    y_1=0.0;
    y_3=0.0;
    y_5=0.0;
}

Returns::Returns(float y_1, float y_3,float y_5){
    this->y_1=y_1;
    this->y_3=y_3;
    this->y_5=y_5;
}


Returns::~Returns(){}


float Returns::gety_1(){
    return y_1;
}


float Returns::gety_3(){
    return y_3;
}


float Returns::gety_5(){
    return y_5;
}