#ifndef DLAPCODES_STATE_H
#define DLAPCODES_STATE_H

#include <vector>
#include <list>
#include <memory>

/*
 * dynamic states definition
 * including charge, ladles and machines
 * use only indices instead of lists
 */

class Charge
{
public:
    /*
     * u: current machine; u=-1 if no ladle assigned; u=0 if ladle assigned but modification not yet completed;
     * u > 0 if being processed on machine u; u=-2 if completed
     * k: current ladle; k=-1 if no ladle assigned
     * e: end time of the operation on u; e=0 if not yet started
     */
    int u;
    int k;
    double e;
    Charge(): u(-1), k(-1), e(0.0) {};
};
typedef std::shared_ptr<Charge> Cptr;

class Ladle
{
public:
    /*
     * i: the served charge idx, -1 if none;
     * b: the service start time; b<=t if service has started; b>t if service not yet started
     * isOpen: whether the ladle is open
     */
    int i;
    int b;
    bool isOpen;
    Ladle() :i(-1), b(0.0), isOpen(false) {};
};
typedef std::shared_ptr<Ladle> Lptr;

class Machine
{
    /*
     * i: the last processing/processed charge idx on the machine
     * r: release time; r>=t if operation being processed; r<t if operation completes but the successive has not begin
     */
    int i;
    double r;
    Machine() : i(0), r(0.0) {};
};
typedef std::shared_ptr<Machine> Mptr;

class State
{
public:
    std::vector<Cptr> charges;
    std::vector<Lptr> ladles;
    std::vector<Mptr> machines;

    // the charges in production; u>=0
    std::list<Cptr> N0;
    // the charges before production; u=-1
    std::list<Cptr> Nt;

    State();
private:
    void ReadData();

};

#endif //DLAPCODES_STATE_H
