#ifndef DLAPCODES_PROBLEM_H
#define DLAPCODES_PROBLEM_H

#include <vector>


class ChargeData
{
public:
    std::vector<int> us;        //indices of machines
    std::vector<double> ss;     //set start time
    std::vector<double> es;     //set end time
    ChargeData(const std::vector<int>& us_, const std::vector<double>& ss_, const std::vector<double>& es_) :us(us_), ss(ss_), es(es_){};
};

class MachineData
{
public:
    std::vector<int> cs;    //indices of charges
    double sTime;           //shortest operation time
    double lTime;           //longest operation time
    MachineData(const std::vector<int>& cs_, double sTime_, double lTime_) :cs(cs_), sTime(sTime_), lTime(lTime_) {};
};

class Data
{
public:
    std::vector<ChargeData> charges;
    std::vector<MachineData> machines;

    int K;          //number of ladles free to use
    int KSum;       //total number of ladles

    double sTrans;  //shortest transfer time
    double fTrans;  //longest transfer time

    Data() {};
    void ReadData();

};


#endif //DLAPCODES_PROBLEM_H
