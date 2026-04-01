#include "TrainTrack.h"
#include <iostream>

bool TrainTrack::autoDispatch = false;

TrainTrack::TrainTrack()
    : firstLocomotive(nullptr),
      lastLocomotive(nullptr),
      destination(Destination::OTHERS),
      totalWeight(0), trainCounter(0)
{
}

TrainTrack::TrainTrack(Destination _dest)
    : firstLocomotive(nullptr),
      lastLocomotive(nullptr),
      destination(_dest),
      totalWeight(0), trainCounter(0)
{
}

TrainTrack::~TrainTrack()
{
    // TODO: If track is deconstucting, 
    // depart all of the trains
    // Handle pointers as necessary

    Train *current = firstLocomotive; //destructer
    while (current) {
        Train *next = current->getNext();
        delete current;
        current = next;
    }

    //reset all pointers and weights
    firstLocomotive = nullptr;
    lastLocomotive = nullptr;
    totalWeight = 0;
}

// Given to you ready
std::string TrainTrack::generateTrainName()
{
    ++trainCounter;
    return "Train_" + destinationToString(destination) + "_" + std::to_string(trainCounter);
}

void TrainTrack::addTrain(Train *train) //adds a train to the end of the this track
{
    // TODO: Add a train to the end (rear) of this track

    // TODO: Hadle Auto-dispatch rule:
    //   If adding this train causes AUTO_DISPATCH_LIMIT to overflow
    //   and auto-dispatch is enabled, repeatedly dispatch (depart) trains
    //   from the front until there is enough capacity.
    //      use: std::cout << "Auto-dispatch: departing " << departed->getName() << " to make room.\n";


    if (!train) return;

    train->setNext(nullptr);

    if (lastLocomotive) {
        //track is not empty
        lastLocomotive->setNext(train);
        lastLocomotive = train;
    }
    else {
        //track is empty
        firstLocomotive = train;
        lastLocomotive = train;
    }

    totalWeight += train->getTotalWeight(); //update total weight

    //Auto-dispatch logic: If enabled and weight limit exceeded,
    // dispatch trains from the front until under the limit
    while (autoDispatch && totalWeight > AUTO_DISPATCH_LIMIT) {
        Train *departed = departTrain();
        //if (!departed) {
            //break;
        //}
        std::cout << "Auto-dispatch: departing " << departed->getName() << " to make room." <<std::endl;
        delete departed;
    }
}

Train *TrainTrack::departTrain()
{
    // TODO: Remove the first train (front of the track) and return it.
    // use: std::cout << "Train " << removed->name << " departed from Track " << destinationToString(destination) << "." << std::endl;

    if (!firstLocomotive) {
        return nullptr;
    }

    Train *removed = firstLocomotive;

    firstLocomotive = removed->getNext(); //removes the first one
    removed->setNext(nullptr); //clear the next pointer of removed one

    //if tracks becomes empty, update last pointer 
    if (firstLocomotive == nullptr) {
        lastLocomotive = nullptr;
    }
    
    totalWeight -= removed->getTotalWeight();

    std::cout << "Train " << removed->getName() << " departed from Track " << destinationToString(destination) << "." << std::endl;

    return removed;
}

bool TrainTrack::isEmpty() const
{
    // TODO: Return true if there are no trains on this track.

    return firstLocomotive == nullptr;
}

//searches for a train by name in the track
Train *TrainTrack::findTrain(const std::string &name) const
{
    // TODO: Search for a train by name.
    // Return pointer to train if found, nullptr otherwise.

    Train *current = firstLocomotive;
    while (current) { //adı verilen treni ara
        if (current->getName() == name) {
            return current;
        }
        current = current->getNext();
    }
    return nullptr;
}

// Given to you ready
void TrainTrack::printTrack() const
{

    if (isEmpty())
        return;

    Train *current = firstLocomotive;

    std::cout << "[Track " << static_cast<int>(firstLocomotive->destination) << "] ";
    while (current)
    {
        std::cout << current->getName() << "(" << current->getTotalWeight() << "ton)-" << current->wagons << " -> ";
        current = current->getNext();
    }
    std::cout << std::endl;
    //return;
}