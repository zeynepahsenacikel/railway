#include "Train.h"
#include <iostream>
//oldu mu???

Train::Train() : name(""), destination(Destination::OTHERS), totalWeight(0), nextLocomotive(nullptr) {}
Train::Train(const std::string &_name, Destination _dest) : name(_name), destination(_dest), totalWeight(0), nextLocomotive(nullptr) {}
Train::~Train() { //{ clear(); }
    clear();
    nextLocomotive = nullptr;
}

// This function is given to you ready
void Train::appendWagonList(WagonList &wl)
{
    // Makes appendList use move semantics
    wagons.appendList(std::move(wl));
    totalWeight = wagons.getTotalWeight();
}

// This function is given to you ready
void Train::addWagonToRear(Wagon *w)
{
    wagons.addWagonToRear(w);
    totalWeight = wagons.getTotalWeight();
}

void Train::clear() //clear all wagons and resets the total weight
{ 
    //TODO: Do the cleaning as necesssary
    wagons.clear();
    totalWeight = 0;
}

// This function is given to you ready
void Train::print() const
{
    std::cout << "Train " << name << " (" << totalWeight << " tons): ";
    std::cout << wagons << std::endl;
}

Train *Train::verifyCouplersAndSplit(int splitCounter)
{

    // TODO: Verify whether any wagon’s coupler is overloaded.
    // You must traverse from the rear (backmost wagon) toward the front.
    //
    // Splitting rule:
    // Split the train AFTER the overloaded wagon (the overloaded one stays).
    // Use WagonList::splitAtById to detach the overloaded segment into a new WagonList.
    //
    // If no overload occurs, return nullptr (no split needed).
    //
    // If a valid split occurs:
    // new Train should be named "<oldName>_split_<splitCounter>".

    // print message
    // std::cout << "Train " << name << " split due to coupler overload before Wagon " << splitId << std::endl;
    // std::cout << newTrain->wagons << std::endl;

    if (wagons.isEmpty()) { //return if train has no wagons
        return nullptr;
    }

    Wagon *overloadedWagon = wagons.getRear(); //start checking from the rear wagon
    int cumulativeWeight = 0;
    Wagon *splitStartWagon = nullptr;

    while (overloadedWagon) { //traverse from rear to front checking coupler limits
        cumulativeWeight += overloadedWagon->getWeight();
        Wagon *wagonBefore = overloadedWagon->getPrev();

        if (wagonBefore) {
            if (cumulativeWeight > wagonBefore->getMaxCouplerLoad()) {
                splitStartWagon = overloadedWagon;
                break;
            }
        }
        overloadedWagon = wagonBefore;
    }

    if (!splitStartWagon) { //if there is no wagon after the overloaded one
        return nullptr;
    }

    WagonList rightList = wagons.splitAtById(splitStartWagon->getID());
    std::string newName = name + "_split_" + std::to_string(splitCounter);
    Train *newTrain = new Train(newName, destination);
    newTrain->appendWagonList(rightList);
    totalWeight = wagons.getTotalWeight();

    Train *more = newTrain->verifyCouplersAndSplit(splitCounter + 1);

    //create a new train for the split-off segment
    std::cout << "Train " << name << " split due to coupler overload before Wagon " << splitStartWagon->getID() << std::endl;

    std::cout << newTrain->wagons << std::endl;

    if (more) {
        Train *tail = more;
        while (tail->getNext()) {
            tail = tail->getNext();
        }
        tail->setNext(newTrain);
        return more;
    }

    return newTrain;
}