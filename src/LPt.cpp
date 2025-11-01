
#include "LPt.h"

LPt::LPt(const State &state)
: model(env), pubIndices(), mVars(Data::machines.size()), mRefTimes(Data::machines.size()),
cVars(Data::charges.size())
{
    for(int i = 0; i < Data::charges.size(); i++)
    {
        cVars[i].reserve(Data::charges[i].us.size());
        mRefTimes[i].reserve(Data::charges[i].us.size());
    }
    //variables on machines
    for(int u = 0; u < Data::machines.size(); u++)
    {
        mVars[u].reserve(Data::machines[u].cs.size());
        for(const int & cId : Data::machines[u].cs)
        {
            GRBVar s = model.addVar(0, GRB_INFINITY, 1, GRB_CONTINUOUS);
            GRBVar e = model.addVar(0, GRB_INFINITY, 0, GRB_CONTINUOUS);
            //start time no overlap and s > 0
            if(!mVars[u].empty())
            {
                if (Data::machines[u].mType != M_TYPE::C)
                    model.addConstr(mVars[u].back().second - s, GRB_LESS_EQUAL, 0);
                else model.addConstr(mVars[u].back().second - s, GRB_EQUAL, 0);
            }
            else
                model.addConstr(s, GRB_GREATER_EQUAL, 0);
            //production time in determined domain
            model.addConstr(e - s, GRB_GREATER_EQUAL, Data::machines[u].sTime);
            model.addConstr(e - s, GRB_LESS_EQUAL, Data::machines[u].lTime);

            mVars[u].push_back(std::make_pair(s, e));
            cVars[cId].push_back(std::make_pair(s, e));
        }
    }
    //variables of each charge
    for(int i = 0; i < Data::charges.size(); i++)
    {
        GRBVar tmpEndVar = cVars[i][0].second;
        for(auto it = cVars[i].begin()+1; it != cVars[i].end(); it++)
        {
            //transport time between operations
            model.addConstr(it->first - tmpEndVar, GRB_LESS_EQUAL, Data::lTrans);
            model.addConstr(it->first - tmpEndVar, GRB_GREATER_EQUAL, Data::sTrans);
        }
    }

}

void LPt::Solve()
{
    try
    {
        model.optimize();
        //std::cout << "model status: " << model.get(GRB_IntAttr_Status) << std::endl;
    }
    catch (GRBException& e)
    {
        std::cout << "Error code = " << e.getErrorCode() << std::endl;
        std::cout << e.getMessage() << std::endl;
    }
    catch (...)
    {
        std::cout << "Exception during optimization" << std::endl;
    }
    //write into mRefTimes
    for(int u = 0; u < mVars.size(); u++)
    {
        const auto& varVec = mVars[u];
        for(int idx = 0; idx < varVec.size(); idx++)
        {
            mRefTimes[u][idx] = std::make_pair(varVec[idx].first.get(GRB_DoubleAttr_X),
                                               varVec[idx].second.get(GRB_DoubleAttr_X));
        }
    }

}


