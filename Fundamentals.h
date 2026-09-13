#ifndef FUNDAMENTALS_H
#define FUNDAMENTALS_H
class Fundamentals{
    protected:
        float peratio;
        float pbratio;
        float debt_to_equity;
        float roe;
        float Cagr_3y;
    public:
        Fundamentals();
        Fundamentals(float peratio,float pbratio,float debt_to_equity,float roe,float Cagr_3y);
        ~Fundamentals();
        float get_peratio();
        float get_pbratio();
        float get_debt_to_equity();
        float get_roe();
        float get_Cagr_3y();
};
#endif