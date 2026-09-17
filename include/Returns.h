#ifndef RETURNS_H
#define RETURNS_H

class Returns{
    protected:
        float y_1;
        float y_3;
        float y_5;
    public:
        Returns();
        Returns(float y_1, float y_3,float y_5);
        ~Returns();
        float gety_1();
        float gety_3();
        float gety_5();

};
#endif