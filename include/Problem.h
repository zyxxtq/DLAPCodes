#ifndef DLAPCODES_PROBLEM_H
#define DLAPCODES_PROBLEM_H

#include <vector>
#include <string>

enum M_TYPE
{
    B=1,    //BOF
    R=2,    //RH
    L=3,    //LF
    C=4     //CC
};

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
    M_TYPE mType;
    MachineData(const std::vector<int>& cs_, double sTime_, double lTime_, M_TYPE mType_)
    :cs(cs_), sTime(sTime_), lTime(lTime_), mType(mType_) {};
};

class Data
{
public:
    static std::vector<ChargeData> charges;
    static std::vector<MachineData> machines;

    static int K;          //number of ladles free to use
    static int KSum;       //total number of ladles

    static double sTrans;  //shortest transfer time
    static double lTrans;  //longest transfer time

private:
    static void ReadData(std::string fileName);

};


#endif //DLAPCODES_PROBLEM_H
