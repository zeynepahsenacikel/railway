#include "RailMarshal.h"
#include <iostream>
#include <sstream>
#include <algorithm>

RailMarshal::RailMarshal()
{
    // TODO: Initialize each track in the departure yard.
    // Each TrainTrack corresponds to one Destination.

    for (int i=0; i < NUM_DESTINATIONS_INT; ++i) {
        departureYard[i] = TrainTrack(static_cast<Destination>(i));
    }
}

RailMarshal::~RailMarshal()
{
    // TODO: Cleanup remaining trains, prevent memory leaks
    for (int i=0; i < NUM_DESTINATIONS_INT; ++i) {
        Train *t = nullptr;
        while (!departureYard[i].isEmpty())
        {
            t = departureYard[i].departTrain();
            if(t) {
                delete t; //free the memory of the departed train
            }
        }
    }
    classificationYard.clear(); //clear all wagons from the classification yard
}

// Getter (ready)
ClassificationYard &RailMarshal::getClassificationYard()
{
    return classificationYard;
}

// Getter (ready)
TrainTrack &RailMarshal::getDepartureYard(Destination dest)
{
    int idx = static_cast<int>(dest);
    return departureYard[idx];
}

void RailMarshal::processCommand(const std::string &line)
{
    // TODO: Parse user commands from input lines.

    // if ADD_WAGON
    // Use: std::cout << "Error: Invalid ADD_WAGON parameters.\n";
    // Use: std::cout << "Wagon " << *w << " added to yard." << std::endl;

    // if REMOVE_WAGON
    // Use: std::cout << "Error: Invalid REMOVE_WAGON parameters.\n";
    // Use: std::cout << "Wagon " << id << " removed." << std::endl;
    // Use: std::cout << "Error: Wagon " << id << " not found." << std::endl;

    // if ASSEMBLE_TRAIN
    //  Use: std::cout << "Error: Invalid ASSEMBLE_TRAIN parameters.\n";
    //  Use: std::cout << "No wagons to assemble for " << destStr << std::endl;
    //  verify couplers and possibly split (deterministic)
    //  Keep splitting the *front* train until no more overloaded couplers found
    //  create new train with same destination and name suffix
    //  use std::cout << "Train " << newTrain->getName() << " assembled after split with "
    //  << newTrain->getWagons()<< " wagons." << std::endl;
    // use std::cout << "Train " << t->getName() << " assembled with " << t->getWagons() << " wagons." << std::endl;

    // if DISPATCH_TRAIN
    //  use: std::cout << "Error: Invalid DISPATCH parameters.\n";
    //  use: std::cout << "Error: No trains to dispatch from track " << destStr << ".\n";
    //  use:  std::cout << "Dispatching " << train->getName() << " (" << t->getTotalWeight() << " tons)." << std::endl;

    // if PRINT_YARD
    //  use std::cout << "--- classification Yard ---\n";

    // if PRINT_TRACK
    //  use std::cout << "Error: Invalid PRINT_TRACK parameters.\n";

    // if AUTO_DISPATCH <ON/OFF>
    // Enable or disable automatic dispatch when weight exceeds limits.
    // std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
    // print "Auto dispatch "enabled" / "disabled"

    // if CLEAR
    // Completely reset the system (yard + departure tracks).
    // std::cout << "System cleared." << std::endl;

    // else std::cout << "Error: Unknown command '" << cmd << "'" << std::endl;

    std::stringstream ss(line);
    std::string cmd;
    ss>>cmd; //extract the main command keyword

    if (cmd.empty()) {return;}

    if (cmd == "ADD_WAGON") { //adds a wagon to the classification yard
        int id, weight, maxCouplerLoad;
        std::string cargoStr, destStr;

        if(!(ss >> id >> cargoStr >> destStr >> weight >> maxCouplerLoad)) {
            std::cout << "Error: Invalid ADD_WAGON parameters.\n";
            return;
        }
        CargoType cargo = parseCargo(cargoStr);
        Destination dest = parseDestination(destStr);

        Wagon *w = new Wagon(id, cargo, dest, weight, maxCouplerLoad);
        classificationYard.insertWagon(w);

        std::cout << "Wagon " << *w << " added to yard." << std::endl;
    }

    else if (cmd == "REMOVE_WAGON") { //removes a wagon by its id from the classification yard
        int id;
        if (!(ss >> id)) {
            std::cout << "Error: Invalid REMOVE_WAGON parameters.\n";
            return;
        }
        bool removed = false;
        for (int i = 0; i < NUM_DESTINATIONS_INT; ++i) {
            for (int j = 0; j < NUM_CARGOTYPES_INT; ++j)
            {
                Wagon *w = classificationYard.getBlockTrain(i,j).detachById(id);
                if (w)
                {
                    std::cout << "Wagon " << id << " removed." << std::endl;
                    delete w;
                    removed = true;
                    break;
                }
            }
            if (removed) break;
        }
        if (!removed) {
            std::cout << "Error: Wagon " << id << " not found." << std::endl;
        }
        return;
    }

    else if (cmd == "ASSEMBLE_TRAIN") { //assembles a train for a spesific destination from wagons in th cy
        std::string destStr;
        if (!(ss >> destStr)) {
            std::cout << "Error: Invalid ASSEMBLE_TRAIN parameters.\n";
            return;
        }
        Destination dest = parseDestination(destStr);
        TrainTrack &track = getDepartureYard(dest);

        std::string trainName = track.generateTrainName();
        Train *t = classificationYard.assembleTrain(dest, trainName);

        if (t == nullptr) {
            std::cout << "No wagons to assemble for " << destStr << std::endl;
            return;
        }
        int splitCounter = 1;
        Train *splitTrain = nullptr;
        Train *lastSplitChain = nullptr;
        //splitTrain = t->verifyCouplersAndSplit(splitCounter);

        while (true) {
            Train * newSplit = t->verifyCouplersAndSplit(splitCounter);
            if (newSplit) { //bölünecek yeni yer buldu
                splitCounter++;
                if (splitTrain == nullptr) { //bölünmüş tren zincirin sonuna
                    splitTrain = newSplit;
                    lastSplitChain = newSplit;
                } else { //zincirin sonunu bul
                    Train *current = lastSplitChain;
                    while (current->getNext()) {
                        current = current->getNext();
                    }
                    current->setNext(newSplit);
                    lastSplitChain = newSplit;
                }
                //bölünme gerekiyosa devam eder
            } else { //there is no more split
                break;
            }
        }

        if (splitTrain) {
            Train* currentSplit = splitTrain;
            Train *nextSplit = nullptr;

            while (currentSplit) {
                nextSplit = currentSplit->getNext();
                currentSplit->setNext(nullptr);

                std::cout << "Train " << currentSplit->getName() << " assembled after split with " << currentSplit->getWagons()<< " wagons." << std::endl;
                track.addTrain(currentSplit);
                currentSplit = nextSplit;
            }
            std::cout << "Train " << t->getName() << " assembled with " << t->getWagons() << " wagons." << std::endl;
            track.addTrain(t);

        }
        else {
        track.addTrain(t);
        std::cout << "Train " << t->getName() << " assembled with " << t->getWagons() << " wagons." << std::endl;
        }
    }

    else if (cmd == "DISPATCH_TRAIN") { //dispatches the next train from a spesific departure yard
        std::string destStr;
        if ( !(ss >> destStr)) {
            std::cout << "Error: Invalid DISPATCH parameters.\n";
            return;
        }

        Destination dest = parseDestination(destStr);
        TrainTrack &track = getDepartureYard(dest);

        if (track.isEmpty()) {
            std::cout << "Error: No trains to dispatch from track " << destStr << ".\n";
            return;
        }

        Train *train = track.departTrain();
        std::cout << "Dispatching " << train->getName() << " (" << train->getTotalWeight() << " tons)." << std::endl;
        delete train;
    }

    else if ( cmd == "PRINT_YARD") { //prints the current state of the cy
        std::cout << "--- classification Yard ---\n";
        classificationYard.print();
        return;
    }

    else if (cmd == "PRINT_TRACK") { //prints the current state of spesific departure yard
        std::string destStr;
        if (!(ss >> destStr)) {
            std::cout << "Error: Invalid PRINT_TRACK parameters.\n";
            return;
        }
        Destination dest = parseDestination(destStr);
        int idx = static_cast<int>(dest);
        departureYard[idx].printTrack();
    }

    else if (cmd == "AUTO_DISPATCH") { //enables or disables automatic dispatch when train weight exceeds limits
        std::string modeStr;
        if (!(ss >> modeStr)) {
            std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
            return;
        }

        std::string upperMode = toUpper(modeStr);
        if (upperMode == "ON") {
            TrainTrack::autoDispatch = true;
            std::cout << "Auto dispatch enabled" << std::endl;
        }
        else if (upperMode == "OFF") {
            TrainTrack::autoDispatch = false;
            std::cout << "Auto dispatch disabled" <<std::endl;
        }
        else {
            std::cout << "Error: Invalid AUTO_DISPATCH parameters.\n";
        }
    }

    else if (cmd == "CLEAR") { //clear all wagons from the classification yard
        classificationYard.clear();
        for (int i=0; i < NUM_DESTINATIONS_INT; ++i) {
            Train *t = nullptr;
            while (!departureYard[i].isEmpty()) {
                t = departureYard[i].departTrain();
                if (t) delete t;
            }
        }
        std::cout << "System cleared." << std::endl;
        return;
    }

    else{ //handle unknown commands
        std::cout << "Error: Unknown command '" << cmd << "'" << std::endl;
    }
}

void RailMarshal::dispatchFromTrack(Destination track) //prints the status of the entire departure yard
{
    // TODO: Dispatch the next train (frontmost) from the specified track.
    // std::cout << "Error: No trains to dispatch from Track " << destIndex << ".\n";
    /*std::cout << "Train " << t->getName()
              << " departed from Track " << destIndex
              << " (" << destinationToString(static_cast<Destination>(destIndex)) << ").\n";
     */

     TrainTrack &trackRef = getDepartureYard(track);

     if (trackRef.isEmpty()) {
        std::string destStr = destinationToString(track);
        std::cout << "Error: No trains to dispatch from Track " << destStr << ".\n";
        return;
     }

     Train *trainToDispatch = trackRef.departTrain();
     std::cout << "Dispatching " << trainToDispatch->getName() << " (" << trainToDispatch->getTotalWeight() << " tons)." << std::endl;

     delete trainToDispatch;
}

void RailMarshal::printDepartureYard() const
{
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
    {
        std::cout << "Track " << i << " ("
                  << destinationToString(static_cast<Destination>(i)) << "):\n";
        departureYard[i].printTrack();
    }
}

// Debug helper functions
void RailMarshal::printStatus() const
{
    std::cout << "--- classification Yard ---\n";
    classificationYard.print();

    std::cout << "--- Departure Yard ---\n";
    for (int i = 0; i < static_cast<int>(Destination::NUM_DESTINATIONS); ++i)
    {
        departureYard[i].printTrack();
    }
}
