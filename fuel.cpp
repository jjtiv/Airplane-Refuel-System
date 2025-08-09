// UMBC - CMSC 341 - Spring 2023 - Proj1
// Author: Jonas Tividor
// Mohammed Donayaee
// CMSC341
#include "fuel.h"

FuelSys::FuelSys(){
    //Default Constructor, just sets m_current to nullptr.
    m_current = nullptr;
}
FuelSys::~FuelSys(){
    /*
    Deconstructor for FuelSys, no return or parameters
    */
    Tank* curr = m_current->m_next; //two dummy pointers to iterate over all Tanks in object
    Tank* curr2 = m_current->m_next->m_next;
    while (curr != m_current) { //while loop that iterates over all tanks
        if (curr->m_pumps != nullptr) {//checks if the tank has pumps
            Pump* temp = curr->m_pumps;//creates two dummy pointers to iterate over all pumps
            Pump* next = temp->m_next;
            while (next != nullptr) {//iterates over all pumps in a single tank
                delete temp;//deletes pump
                temp = next;//moves to next pump
                next = next->m_next;
            }
            delete temp;//deletes first pump
            temp = nullptr;
        }
        delete curr;//deletes entire tank
        m_current->m_next = curr2;//updates new m_current
        curr = curr2;//shifts pointer
        curr2 = curr2->m_next;
    }
    if (curr2->m_pumps != nullptr) {//checks if final tank has pumps
        Pump* temp = curr2->m_pumps;//creates dummy pointers to iterate over pumps
        Pump* next = temp->m_next;
        while (next != nullptr) {//iterates over all pumps
            delete temp;//delete pump
            temp = next;//shifts to next pump
            next = next->m_next;
        }
        delete temp;//deletes final pump
        temp = nullptr;
    }
    
    
    delete curr2;//deletes final tank
    curr = nullptr;//makes everything nullptr just in case
    curr2 = nullptr;
}
bool FuelSys::addTank(int tankID, int tankCap, int tankFuel = 0) {
    /*
    Function that adds a tank to an empty or preexisting list of tanks.
    @param tankID - Integer for new tank's reference ID
    @param tankCap - Integer for new tank's cap for fuel
    @param tankFuel - Integer for amount of fuel in new tank, defaulted to 0.
    @return boolean if a tank was added successfully
    */
    
    if (tankCap < MINCAP) {//Checks to make sure tank has at least the minimum capactity
        return false;
    }
    if (tankID < 0) {//makes sure tank ID is positive
        return false;
    }
    if (m_current == nullptr) {//checks if there is a tank in the list yet
        Tank* added = new Tank(tankID, tankCap, tankFuel);//creates new tank
        m_current = added;//sets m_current to the new tank instead of nullptr
        m_current->m_next = m_current;//creates a circular linked list
        return true;
    }
    if (findTank(tankID)) {//checks if the tank ID is already used in the list of tanks
        return false;
    }
    Tank* added = new Tank(tankID, tankCap, tankFuel);//creates new tank object
    added->m_next = m_current->m_next;//links it to the first obj in list
    m_current->m_next = added;//gets previous node to point to new node
    m_current = m_current->m_next;//updates m_current to keep it as the last node in list
    return true;
    
}
bool FuelSys::removeTank(int tankID){
    /*
    Removes a tank from the system. Should work if one tank is present or if a middle tank is removed.
    @param tankID - int ID of the tank to be removed
    @return - returns boolean if a tank was removed successfully
    */
    if (findTank(tankID) == false) {//checks if the tank to be removed actually exists
        return false;
    }
    Tank* temp = m_current;//creates two dummy pointers to keep the list in check
    Tank* temp2 = nullptr;
    if (m_current->m_tankID == m_current->m_next->m_tankID) {//checks if only one tank exists in the list
        
        delete temp;//deletes the tank
        temp = nullptr;
        m_current = nullptr;
        return true;
    }
    do {//iterates over all tanks
        if (temp->m_next->m_tankID == tankID) {//finds the correct tank
            temp2 = temp->m_next;//creates a hole in the linked list to exclude the node to be removed
            temp->m_next = temp2->m_next;
            temp2->m_next = nullptr;//nullptrs node to be removed's m_next
            if (temp2 == m_current) {//checks if node is last node in list
                m_current = temp;
            }
            if (temp2->m_pumps != nullptr) {//checks if there are pumps in tank
                Pump* curr = temp2->m_pumps;
                while (curr != nullptr) {//deletes all pumps using dummy point and iterating
                    removePump(temp2->m_tankID, curr->m_pumpID);
                    curr = curr->m_next;
                }
            }
            delete temp2;//deletes tank
            return true;
        }
        temp = temp->m_next;
    } while (temp != m_current);
    return false;
}
bool FuelSys::findTank(int tankID){
    /*
    Finds a tank in the system and makes it the m_next of m_current
    @param tankID - int ID of the tank to be found
    @return bool, true if the tank is found
    */
    Tank* find = m_current;//dummy pointer
    if (find == nullptr) {//checks if there are any tanks in the list
        return false;
    }
    do {//iterates over all tanks in list
        if (find->m_tankID == tankID) {//checks for target tank to find
            Tank* restate = m_current;//creates dummy pointer
            do {//iterates over all tanks
                if (restate->m_next->m_tankID == tankID) {//checks if target tank next is current tank
                    m_current = restate;//makes target tank the next of m_current
                }
                restate = restate->m_next;
            } while (restate != m_current);
            return true;
        }
        find = find->m_next;
    } while (find != m_current);
    return false;
}
bool FuelSys::addPump(int tankID, int pumpID, int targetTank){
    /*
    Adds a pump to a certain tank in the fuel system.
    @param tankID - int ID of the tank to add the pump
    @param pumpID - int ID of the pump to be added
    @param targetTank - int ID of the tank that recieves fuel from the added pump
    @return boolean if pump was returned successfully
    */
    if (m_current == nullptr) {//checks if there's any tanks in the list
        return false;
    }
    Tank* curr = m_current;//creates dummy pointer
    bool tankIDexists = false;//bunch ole booleans to make sure all variables needed exist
    bool targetIDexists = false;
    bool pumpIDExists = false;

    if (findTank(tankID)) {//checks if tank to get pump exists
        tankIDexists = true;
    }
    if (findTank(targetTank)) {//checks if tank to recieve fuel exists
        targetIDexists = true;
    }

    do {//iterates over all tanks
        Pump* dummy = curr->m_pumps;
        bool kick = false;//bool to break look in case needed
        while (dummy != nullptr && kick == false) {//iterates to see if a pump with the given ID already exists
            if (dummy->m_pumpID == pumpID && curr->m_tankID == tankID) {
                pumpIDExists = true;
                kick = true;
            }
            dummy = dummy->m_next;
        }
        curr = curr->m_next;
    } while (curr != m_current);
    if (tankIDexists == true && targetIDexists == true && pumpIDExists == false) {//continues if all variables are existing or not
        Tank* final = m_current->m_next;//dummy pointer of all tanks
        while (final != nullptr) {//checks to make sure tanks exist
            if (final->m_tankID == tankID) {//finds correct pump reciever based on tank ID
                Pump* myPump = new Pump(pumpID, targetTank);//dummy pointer to a new pump
                if (final->m_pumps == nullptr) {//checks if a pump exists yet
                    final->m_pumps = myPump;//adds pump
                }
                else {
                    final->m_pumps->m_next = myPump;//adds pump at end of list
                }
                return true;
            }
            final = final->m_next;
        }
    }
    return false;
}
bool FuelSys::removePump(int tankID, int pumpID){
    /*
    Removes a pump from a tank
    @param tankID - int ID of tank to lose a pump
    @param pumpID - int ID of pump to be obliterated
    @return bool if a pump was removed successfully
    */
    if (findTank(tankID) == false) {//checks to make sure tank exists
        return false;
    }
    Tank* curr = m_current;//dummy pointers to tanks
    Tank* target = m_current;
    do {//iterates over all tanks
        if (tankID == curr->m_tankID) {//checks if this is the target tank to lost pump
            target = curr;//tracks it
        }
        curr = curr->m_next;
    } while (curr != m_current);
    Pump* temp = target->m_pumps;//dummy pump pointer
    if (temp == nullptr) {//checks if any pump exists
        return false;
    }
    if (temp->m_next == nullptr && temp->m_pumpID == pumpID) {//checks if only one pump exists and matches
        delete temp;//deletes pump
        temp = nullptr;
        target->m_pumps = nullptr;
        return true;
    }
    Pump* prev = target->m_pumps;
    if (temp->m_pumpID == pumpID) {//checks if first pump is pump to be found
        prev = temp->m_next;//updates pointers
        delete temp;//deletes pump
        temp = nullptr;
        target->m_pumps = prev;
        return true;
    }
    while (temp->m_next != nullptr) {//iterates over all pumps in tank
        if (temp->m_next->m_pumpID == pumpID) {//checks if pump matches pump to be deleted
            prev = temp;//updates pointers of list
            temp = temp->m_next;
            prev->m_next = temp->m_next;
            delete temp;//deletes pump
            temp = nullptr;
            return true;
        }
        temp = temp->m_next;
    }
    return false;


}
int FuelSys::totalFuel() const{
    /*
    Returns the total fuel of everything in the system.
    @return - integer of total fuel in system.
    */
    Tank* curr = m_current;//dummy pointer to tanks
    int totalFuel = 0;//variable for total fuel
    if (m_current == nullptr) {//checks if any tanks exist
        return totalFuel;
    }
    do {//iterates over all tanks
        totalFuel += curr->m_tankFuel;//adds up fuel
        curr = curr->m_next;
    } while (curr != m_current);
    return totalFuel;
}
bool FuelSys::drain(int tankID, int pumpID, int fuel){
    /*
    Distributes fuel from one tank to another through a pump
    @param tankID- int ID of tank with pump
    @param pumpID- int ID of pump to be used
    @param fuel- int of amount of fuel to transfer
    @return - true if fuel was successfully distributed
    */
    if (findTank(tankID) == false) {//checks if tank actually exists
        return false;
    }
    Tank* curr = m_current;//dummy pointers to tanks
    Tank* target = m_current;
    do {//iterates over all tanks
        if (curr->m_tankID == tankID) {//finds correct tank to use
            target = curr;
        }
        curr = curr->m_next;
    } while (curr != m_current);
    Pump* temp = target->m_pumps;//dummy pointer to pumps
    bool pumpExists = false;
    while (temp != nullptr) {//iterates over all pumps
        if (temp->m_pumpID == pumpID) {//checks if pump exists
            pumpExists = true;
        }
        temp = temp->m_next;
    }
    if (pumpExists != true) {//determines existance
        return false;
    }
    Pump* usedPump = target->m_pumps;//dummy pointer to pumps
    while (usedPump->m_pumpID != pumpID) {//iterates to find correct pump to use
        usedPump = usedPump->m_next;
    }
    Tank* targetTank = m_current;//dummy pointer to tanks
    do {//iterates to find correct tank reciever
        targetTank = targetTank->m_next;
    } while (targetTank->m_tankID != usedPump->m_target);
    bool enough = false;//boolean if enough fuel is present
    if (target->m_tankFuel >= fuel) {//determines if enough is present
        enough = true;
    }
    if (targetTank->m_tankFuel + fuel > targetTank->m_tankCapacity && enough) {//determines if target recieves too much fuel and there's enough
        int usedFuel = -1 * (targetTank->m_tankCapacity - fuel - targetTank->m_tankFuel);
        target->m_tankFuel = usedFuel;
        return true;
    }
    if (enough == false && targetTank->m_tankFuel + fuel < targetTank->m_tankCapacity) {//determines if not enough fuel and target recieves less than cap
        target->m_tankFuel = 0;
        targetTank->m_tankFuel = fuel + targetTank->m_tankFuel;
        return true;
    }
    if (targetTank->m_tankFuel + fuel > targetTank->m_tankCapacity && enough == false) {//determines if not enough fuel and target recieves over cap
        int usedFuel = -1 * (targetTank->m_tankCapacity - fuel - targetTank->m_tankFuel);
        target->m_tankFuel = usedFuel;
        return true;
    }
    
    
    return false;
}
bool FuelSys::fill(int tankID, int fuel){
    /*
    Fills tank based on params.
    @param tankID - int ID of tank to recieve fuel
    @param fuel - int of amount of fuel recieved
    @return bool if filled successfully
    */
    Tank* curr = m_current;//dummy pointer to tanks
    do {//iterates over all tanks
        if (curr->m_tankID == tankID) {//makes sure tank can recieve fuel
            curr->m_tankFuel = curr->m_tankFuel + fuel;
            if (curr->m_tankFuel > curr->m_tankCapacity) {
                curr->m_tankFuel = curr->m_tankCapacity;
            }
            return true;
        }
        curr = curr->m_next;
    } while (curr != m_current);
    return false;

}
const FuelSys & FuelSys::operator=(const FuelSys & rhs){
    /*
    Deep copier of Sys class. Overloaded = operator.
    @param rhs - original linked list
    @return - new list with all same data but different memory locations.
    */
    if (this != &rhs) {//checks to make sure they're different
        if (m_current != nullptr) {//checks to make sure lists arent empty
            Tank* curr = m_current->m_next;//dummy pointers
            Tank* curr2 = m_current->m_next->m_next;
            while (curr != m_current) {//iterates to get all tanks created
                if (curr->m_pumps != nullptr) {//checks if pumps exists
                    Pump* temp = curr->m_pumps;//dummy pump pointers
                    Pump* next = temp->m_next;
                    while (next != nullptr) {//deletes pumps
                        delete temp;
                        temp = next;
                        next = next->m_next;
                    }
                    delete temp;
                    temp = nullptr;
                }
                delete curr;
                rhs.m_current->m_next = curr2;
                curr = curr2;
                curr2 = curr2->m_next;
            }
            if (curr2->m_pumps != nullptr) {//deletes last pump
                Pump* temp = curr2->m_pumps;
                Pump* next = temp->m_next;
                while (next != nullptr) {
                    delete temp;
                    temp = next;
                    next = next->m_next;
                }
                delete temp;
                temp = nullptr;
            }
            delete curr2;//deletes tanks
            curr = nullptr;
            curr2 = nullptr;
        }
        if (rhs.m_current == nullptr) {//checks to make sure m_current is nullptr
            m_current = nullptr;
        }
        else {
            Tank* curr = rhs.m_current->m_next;//creates pointer to old tanks
            if (m_current == nullptr) {//makes sure new list is empty
                Tank* added = new Tank(curr->m_tankID, curr->m_tankCapacity, curr->m_tankFuel);//creates new tank
                m_current = added;//updates pointers
                added->m_next = added;
                m_current->m_pumps = new Pump(curr->m_pumps->m_pumpID, curr->m_pumps->m_target);//creates new pump
                Pump* OGdummy = rhs.m_current->m_pumps->m_next;//dummy pointers to pumps old and new
                Pump* dummy = m_current->m_pumps;
                while (OGdummy != nullptr) {//duplicates all pumps
                    Pump* newest = new Pump(OGdummy->m_pumpID, OGdummy->m_target);
                    dummy->m_next = newest;
                    dummy = newest;
                    OGdummy = OGdummy->m_next;
                }
                curr = curr->m_next;
            }
            while (curr != rhs.m_current->m_next) {//iterates over tanks
                Tank* added = new Tank(curr->m_tankID, curr->m_tankCapacity, curr->m_tankFuel);//makes a new tank
                added->m_next = m_current->m_next;//updates pointers
                m_current->m_next = added;
                m_current = added;
                m_current->m_pumps = new Pump(curr->m_pumps->m_pumpID, curr->m_pumps->m_target);//adds the pumps
                Pump* OGdummy = rhs.m_current->m_pumps->m_next;//dummy pointers to pumps new and old
                Pump* dummy = m_current->m_pumps;
                while (OGdummy != nullptr) {//duplicates all the pumps
                    Pump* newest = new Pump(OGdummy->m_pumpID, OGdummy->m_target);//makes new pump
                    dummy->m_next = newest;
                    dummy = newest;
                    OGdummy = OGdummy->m_next;
                }
                curr = curr->m_next;
            }

        }
    }
    return *this;
   
}
void FuelSys::dumpSys() const{
    if (m_current != nullptr){
        Tank* tempTank = m_current->m_next;//we start at front item
        //we continue visting nodes until we reach the cursor
        while(m_current != nullptr && tempTank != m_current){
            cout << "Tank " << tempTank->m_tankID << "(" << tempTank->m_tankFuel << " kg)" << endl;
            // now dump the targets for all pumps in this tank
            // we need to traverse the list of pumps
            dumpPumps(tempTank->m_pumps);
            tempTank = tempTank->m_next;
        }
        //at the end we visit the cursor (current)
        //this also covers the case that there is only one item
        cout << "Tank " << m_current->m_tankID << "(" << m_current->m_tankFuel << " kg)" << endl;
        dumpPumps(tempTank->m_pumps);
        cout << "The current tank is " << m_current->m_tankID << endl;
    }
    else
        cout << "There is no tank in the system!\n\n";
}

void FuelSys::dumpPumps(Pump* pumps) const{
    // this traverses the linked list to the end
    Pump* tempPump = pumps;
    while (tempPump != nullptr){
        cout << " => pump " << tempPump->m_pumpID << "(To tank " << tempPump->m_target << ")" << endl;
        tempPump = tempPump->m_next;
    }
}