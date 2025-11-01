#ifndef DLAPCODES_LPT_H
#define DLAPCODES_LPT_H

#include <vector>
#include <memory>
#include <map>
#include <iostream>

#include "gurobi_c++.h"
#include "Problem.h"
#include "State.h"

typedef std::shared_ptr<GRBVar> GrbPtr;

class LPt
{
public:
    explicit LPt(const State& state);
    const std::vector<std::pair<int, int>>& GetPubIndices() {return pubIndices;};
    void Solve();

    std::vector<std::vector<std::pair<double, double>>> mRefTimes;  //var values, same structure as mVars

private:
    std::vector<std::pair<int, int>> pubIndices;                    //indices of operations that begin before the next epoch

    GRBEnv env;
    GRBModel model;
    std::vector<std::vector<std::pair<GRBVar, GRBVar>>> mVars;      //<machine num, operation num on machine>
    std::vector<std::vector<std::pair<GRBVar, GRBVar>>> cVars;    //<charge id, machine ids of operations>


};


#endif //DLAPCODES_LPT_H
