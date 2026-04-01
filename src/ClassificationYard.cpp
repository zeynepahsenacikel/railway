#include "ClassificationYard.h"
#include <iostream>

ClassificationYard::ClassificationYard() {}
ClassificationYard::~ClassificationYard() { clear(); }

WagonList &ClassificationYard::getBlockTrain(int destination, int cargoType)
{
    return blockTrains[destination][cargoType];
}

WagonList *ClassificationYard::getBlocksFor(Destination dest)
{
    return blockTrains[static_cast<int>(dest)];
}

// Inserts vagon to the corract place at the yard
void ClassificationYard::insertWagon(Wagon *w)
{
    if (!w)
        return;
    int dest = static_cast<int>(w->getDestination());
    int cargo = static_cast<int>(w->getCargoType());
    blockTrains[dest][cargo].insertSorted(w);
}

// Merges multiple blocks into a train while keeping blocks grouped
Train *ClassificationYard::assembleTrain(Destination dest, const std::string &trainName)
{
    // TODO: Collect wagons of the same destination and assemble them into a single Train.

    /**
     * - Blocks of the same cargo type must remain grouped together.
     * - These groups must be appended to the train in descending order
     *   based on their heaviest wagon.
     * - Hazardous cargo (e.g., OIL) must always be placed at the very end of the train,
     *   and only one hazardous block can be included per train.*/

     /**
     * Assembly Rules:
     * - Blocks of the same cargo type must remain grouped together
     * - Groups are appended to the train in descending order based on their heaviest wagon
     * - Hazardous cargo (e.g., OIL) must always be placed at the very end of the train
     * - Only one hazardous block can be included per train for safety reasons
     */

    WagonList *destBlocks = getBlocksFor(dest);

    struct BlockInfo {
        WagonList *listPtr;
        int heaviestWeight;
        CargoType type;
    };

    BlockInfo blocks[NUM_CARGOTYPES_INT];
    int blockCount = 0;
    WagonList *hazardousBlock = nullptr;

    for ( int j=0; j<NUM_CARGOTYPES_INT; j++) {
        WagonList &currentList = destBlocks[j];
        if (!currentList.isEmpty()) {
            CargoType type = static_cast<CargoType>(j);
            if (type == CargoType::HAZARDOUS) {
                if (!hazardousBlock) {
                    hazardousBlock = &currentList;
                }
            }
            else{
                blocks[blockCount] = {
                    &currentList, currentList.getFront()->getWeight(), type
                };
                blockCount++;
            }
        }
    }

    if (blockCount == 0 && !hazardousBlock) {
        return nullptr;
    }

    for (int i=0; i < blockCount-1; ++i) {
        int max_idx = i;
        for (int j = i+1; j < blockCount; ++j) {
            if (blocks[j].heaviestWeight > blocks[max_idx].heaviestWeight) {
                max_idx = j;
            }
        }
        if (max_idx != i) {
            BlockInfo temp = blocks[i];
            blocks[i] = blocks[max_idx];
            blocks[max_idx] = temp;
        }
    }

    Train *newTrain = new Train(trainName, dest);

    for (int i=0; i < blockCount; ++i) {
        WagonList &listToMove = *blocks[i].listPtr;

        Wagon* w = listToMove.getFront();
        newTrain->appendWagonList(listToMove);
    }

    if (hazardousBlock) {
        WagonList &listToMove = *hazardousBlock;
        newTrain->appendWagonList(listToMove);
    }

    return newTrain;
}

bool ClassificationYard::isEmpty() const
{
    /** TODO: Check if the entire classification yard is empty.
     *
     * The yard is empty if every blockTrain list for all destination-cargo pairs is empty.
     */

    for (int i=0; i < NUM_DESTINATIONS_INT; ++i) {
        for (int j= 0; j < NUM_CARGOTYPES_INT; ++j) {
            if (!blockTrains[i][j].isEmpty()) {
                return false; //boş olmayan liste buldu
            }
        }
    }
    return true; //tüm listeler boş
}

void ClassificationYard::clear()
{
    /** TODO: Clear all wagons from the classification yard.
     *
     * Used when resetting or ending the simulation.
     */

    for (int i=0; i < NUM_DESTINATIONS_INT; ++i) {
        for (int j=0; j < NUM_CARGOTYPES_INT; ++j) {
            blockTrains[i][j].clear();
        }
    }
}

// Print function is already implemented to keep output uniform
void ClassificationYard::print() const
{
    for (int i = 0; i < static_cast<int>(Destination::NUM_DESTINATIONS); ++i)
    {
        auto dest = destinationToString(static_cast<Destination>(i));
        std::cout << "Destination " << dest << ":\n";
        for (int j = 0; j < static_cast<int>(CargoType::NUM_CARGOTYPES); ++j)
        {
            if (!blockTrains[i][j].isEmpty())
            {
                auto type = cargoTypeToString(static_cast<CargoType>(j));
                std::cout << "  CargoType " << type << ": ";
                blockTrains[i][j].print();
            }
        }
    }
}