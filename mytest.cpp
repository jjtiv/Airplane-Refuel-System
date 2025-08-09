// Author: Jonas Tividor
// Mohammed Donayaee
// CMSC341
#include "fuel.h"
#include <random>
using namespace std;
enum RANDOM { UNIFORMINT, UNIFORMREAL, NORMAL };
class Random {
public:
    Random(int min, int max, RANDOM type = UNIFORMINT, int mean = 50, int stdev = 20) : m_min(min), m_max(max), m_type(type)
    {
        if (type == NORMAL) {
            //the case of NORMAL to generate integer numbers with normal distribution
            m_generator = std::mt19937(m_device());
            //the data set will have the mean of 50 (default) and standard deviation of 20 (default)
            //the mean and standard deviation can change by passing new values to constructor 
            m_normdist = std::normal_distribution<>(mean, stdev);
        }
        else if (type == UNIFORMINT) {
            //the case of UNIFORMINT to generate integer numbers
            // Using a fixed seed value generates always the same sequence
            // of pseudorandom numbers, e.g. reproducing scientific experiments
            // here it helps us with testing since the same sequence repeats
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_unidist = std::uniform_int_distribution<>(min, max);
        }
        else { //the case of UNIFORMREAL to generate real numbers
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_uniReal = std::uniform_real_distribution<double>((double)min, (double)max);
        }
    }
    void setSeed(int seedNum) {
        // we have set a default value for seed in constructor
        // we can change the seed by calling this function after constructor call
        // this gives us more randomness
        m_generator = std::mt19937(seedNum);
    }

    int getRandNum() {
        // this function returns integer numbers
        // the object must have been initialized to generate integers
        int result = 0;
        if (m_type == NORMAL) {
            //returns a random number in a set with normal distribution
            //we limit random numbers by the min and max values
            result = m_min - 1;
            while (result < m_min || result > m_max)
                result = m_normdist(m_generator);
        }
        else if (m_type == UNIFORMINT) {
            //this will generate a random number between min and max values
            result = m_unidist(m_generator);
        }
        return result;
    }

    double getRealRandNum() {
        // this function returns real numbers
        // the object must have been initialized to generate real numbers
        double result = m_uniReal(m_generator);
        // a trick to return numbers only with two deciaml points
        // for example if result is 15.0378, function returns 15.03
        // to round up we can use ceil function instead of floor
        result = std::floor(result * 100.0) / 100.0;
        return result;
    }

private:
    int m_min;
    int m_max;
    RANDOM m_type;
    std::random_device m_device;
    std::mt19937 m_generator;
    std::normal_distribution<> m_normdist;//normal distribution
    std::uniform_int_distribution<> m_unidist;//integer uniform distribution
    std::uniform_real_distribution<double> m_uniReal;//real uniform distribution
};
class Tester {
public:
    bool addTankNormal(FuelSys& sys, int id) {
        /*
        Checks whether tank was successfully added or not
        @param FuelSys obj
        @param id of tank to check
        @return bool true if test works or not
        */
        bool result = true;
        result = result && (sys.m_current->m_tankID == id);
        return result;

    }
    bool numberOfTankRight(FuelSys& sys, int num) {
        /*
        Checks to see if amount of tanks is correct
        @param FuelSys obj
        @param num of tank to exist
        @return bool true if test works or not
        */
        bool result = true;
        int counter = 0;
        Tank* curr = sys.m_current;
        if (sys.m_current == nullptr) {//iterates over all tanks and counts them
            result = result && (counter == num);
            return result;
        }
        do {
            counter++;
            curr = curr->m_next;
        } while (curr != sys.m_current);
        result = result && (counter == num);
        return result;
    }
    bool removeTankNormal(FuelSys& sys, int id) {
        /*
        Checks to see if removeTank worked
        @param FuelSys obj
        @param id of tank to remove
        @return bool true if test works or not
        */
        bool result = true;
        result = result && !(sys.findTank(id));
        return result;

    }
    bool findTankNormal(FuelSys& sys, int id) {
        /*
        Checks whether tank was found
        @param FuelSys obj
        @param id of tank to find
        @return bool true if test works or not
        */
        bool result = true;
        result = result && sys.findTank(id);
        result = result && (sys.m_current->m_next->m_tankID == id);//checks if it was set to next of current
        return result;
    }
    bool totalFuelNormal(FuelSys& sys, int targetFuel) {
        /*
        Checks whether fuel was added correctly
        @param FuelSys obj
        @param targetFuel of all tanks together
        @return bool true if test works or not
        */
        bool result = true;
        result = result && (sys.totalFuel() == targetFuel);
        return result;

    }
    bool addPumpNormal(FuelSys& sys, int num) {
        /*
        Checks whether pumps were successfully added
        @param FuelSys obj
        @param num of pumps to check
        @return bool true if test works or not
        */
        bool result = true;
        int counter = 0;
        if (sys.m_current == nullptr) {
            result = result && (counter == num);
            return result;
        }
        Tank* curr = sys.m_current;
        do {//iterates over all tanks
            Pump* temp = curr->m_pumps;
            while (temp != nullptr) {//iterates over all pymps
                counter++;//counts pumps
                temp = temp->m_next;
            }
            curr = curr->m_next;
        } while (curr != sys.m_current);
        result = result && (counter == num);
        return result;

    }
    bool removePumpNormal(FuelSys& sys, int tankID, int pumpID) {
        /*
        Checks whether pumps were removed correctly
        @param FuelSys obj
        @param id of tank to remove from
        @param id of pump to remove
        @return bool true if test works or not
        */
        bool result = true;
        Tank* curr = sys.m_current->m_next;
        result = result && (curr->m_pumps->m_pumpID == 2);

        return result;

    }
    bool drainNormal(FuelSys& sys) {
        /*
        Checks whether drain was working correctly
        @param FuelSys obj
        @return bool true if test works or not
        */
        bool result = true;
        result = result && sys.drain(1, 2, 2000);
        result = result && sys.drain(2, 1, 300);

        return result;
    }
    bool testOverloadedEqual(FuelSys& sys, FuelSys& sys2) {
        /*
        Checks whether a deep copy was made
        @param FuelSys obj
        @param FuelSys obj (the new one)
        @return bool true if test works or not
        */
        bool result = true;
        result = result && (sys.m_current != sys2.m_current);//checks ever tank and pump in both systems
        result = result && (sys.m_current->m_pumps != sys2.m_current->m_pumps);
        result = result && (sys.m_current->m_pumps->m_next != sys2.m_current->m_pumps->m_next);

        result = result && (sys.m_current->m_next != sys2.m_current->m_next);
        result = result && (sys.m_current->m_next->m_pumps != sys2.m_current->m_next->m_pumps);
        result = result && (sys.m_current->m_next->m_pumps->m_next != sys2.m_current->m_next->m_pumps->m_next);

        result = result && (sys.m_current->m_next->m_next != sys2.m_current->m_next->m_next);
        result = result && (sys.m_current->m_next->m_next->m_pumps != sys2.m_current->m_next->m_next->m_pumps);
        result = result && (sys.m_current->m_next->m_next->m_pumps->m_next != sys2.m_current->m_next->m_next->m_pumps->m_next);
        return result;
    }
};
int main() {
    FuelSys sys;
    Tester tester;
    cout << "Welcome to the tester class for FuelSys. Remember 1 = True and 0 = False!" << endl;
    cout << endl;
    //Normal addTank test
    cout << "Testing normal addTank cases: Expected return of true, true, true." << endl;
    sys.addTank(1, DEFCAP, 3000);
    cout << tester.addTankNormal(sys, 1);
    sys.addTank(2, DEFCAP, 3000);
    cout << " " << tester.addTankNormal(sys, 2);
    sys.addTank(3, DEFCAP, 3000);
    cout << " " << tester.addTankNormal(sys, 3) << endl;
    //Checks if right amount were made
    cout << "Testing if 3 tanks were created and attached together: Expected true of 3 tanks." << endl;
    cout << tester.numberOfTankRight(sys, 3) << endl;
    //Error cases for addTank
    cout << "Testing error cases for addTank: Expected return of false false." << endl;
    sys.addTank(2, DEFCAP, 3000);
    cout << tester.addTankNormal(sys, 2);
    sys.addTank(-1, DEFCAP, 3000);
    cout << " " << tester.addTankNormal(sys, -1) << endl;
    cout << endl;
    //Test for normal cases of removeTank
    cout << "Testing normal cases for removeTank: Expected return of true true true." << endl;
    sys.removeTank(1);
    cout << tester.removeTankNormal(sys, 1);
    sys.removeTank(2);
    cout <<" " << tester.removeTankNormal(sys, 2);
    sys.removeTank(3);
    cout << " " << tester.removeTankNormal(sys, 3) << endl;;
    //Makes sure right amount of tank exists
    cout << "Testing to make sure tank count updated: Expected true of 0 tanks." << endl;
    cout << tester.numberOfTankRight(sys, 0) << endl;
    for (int i = 1; i <= 3; i++) {
        sys.addTank(i, DEFCAP, 3000);
    }
    //Test error cases for removeTank
    cout << "Testing error cases for removeTank: Expected return of true." << endl;
    sys.removeTank(-2);
    cout << tester.removeTankNormal(sys, -2) << endl;
    cout << endl;
    //Test normal cases for findTank
    cout << "Testing normal cases for findTank: Expected return of true true true." << endl;
    cout << tester.findTankNormal(sys, 1) << " " << tester.findTankNormal(sys, 2) << " " << tester.findTankNormal(sys, 3) << " " << endl;
    //Test error cases for findTank
    cout << "Testing error cases for findTank: Expected return of false." << endl;
    cout << tester.findTankNormal(sys, 6) << endl;
    cout << endl;
    //Test normal cases for totalFuel
    cout << "Testing normal cases for totalFuel: Expected return of true." << endl;
    cout << tester.totalFuelNormal(sys, 9000) << endl;
    //test error cases for totalFuel
    cout << "Testing error cases for totalFuel: Expected return of true." << endl;
    sys.removeTank(1);
    sys.removeTank(2);
    sys.removeTank(3);
    cout << tester.totalFuelNormal(sys, 0) << endl;
    for (int i = 1; i <= 3; i++) {
        sys.addTank(i, DEFCAP, 3000);
    }
    cout << endl;
    //Test normal cases for addPump
    cout << "Testing normal cases for addPump: Expected return of true of 6 pumps." << endl;
    sys.addPump(1, 1, 2);
    sys.addPump(1, 2, 2);
    sys.addPump(2, 1, 1);
    sys.addPump(2, 2, 1);
    sys.addPump(3, 1, 1);
    sys.addPump(3, 2, 1);
    cout << tester.addPumpNormal(sys, 6) << endl;
    //test error cases for addPump
    cout << "Testing error cases for addPump: Expected return of true of 6 pumps." << endl;
    sys.addPump(5, 2, 1);
    sys.addPump(1, 1, 3);
    cout << tester.addPumpNormal(sys, 6) << endl;
    cout << endl;
    //Test normal cases for removePump
    cout << "Testing cases for removePump: Expected return of true true true with no pumps with ID 1 in any tank." << endl;
    sys.removePump(1,1);
    cout << tester.removePumpNormal(sys, 1, 1);
    sys.removePump(2, 1);
    cout << " " << tester.removePumpNormal(sys, 1, 1);
    sys.removePump(3, 1);
    cout << " " << tester.removePumpNormal(sys, 1, 1) << endl;
    sys.addPump(1, 1, 2);
    sys.addPump(2, 1, 2);
    sys.addPump(3, 1, 2);
    //Testing error cases for removePump
    cout << "Testing error cases for removePump: Expected true true true due to program not doing anything to error cases." << endl;
    sys.removePump(5, 2);
    cout << tester.removePumpNormal(sys, 5, 2);
    sys.removePump(0, 2);
    cout << " " << tester.removePumpNormal(sys, 0, 2);
    sys.removePump(-1, 1);
    cout << " " << tester.removePumpNormal(sys, 1, 1) << endl;
    cout << endl;
    //Testing normal cases for drain.
    cout << "Testing normal cases for drain: Expected true for predetermined cases." << endl;
    cout << tester.drainNormal(sys) << endl;
    //Testing error cases for drain
    cout << "Testing error cases for drain: Expected false." << endl;
    cout << tester.drainNormal(sys) << endl;
    cout << endl;
    //Testing to make sure overloaded assignment works.
    cout << "Testing normal cases for overloaded assignment operator. Expected true." << endl;
    FuelSys sys2;
    sys2 = sys;
    cout << tester.testOverloadedEqual(sys, sys2) << endl;
    sys.dumpSys();

    return 0;
}