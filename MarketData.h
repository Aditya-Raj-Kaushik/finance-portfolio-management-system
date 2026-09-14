#ifndef MARKETDATA_H
#define MARKETDATA_H
class Marketdata{
    protected:
        float price;
        long int volume;
    public:
        Marketdata();
        Marketdata( float price,long int volume);
        ~Marketdata();
        float getPrice();
        long int getVolume();
};
#endif