#include "WagonList.h"
//oldu mu??
#include <iostream>
#include <ostream>

WagonList::~WagonList() { clear(); }

void WagonList::clear()
{
    // TODO: Delete all Wagon objects in this list and reset pointers.
    Wagon* current = front;
    Wagon *nextWagon = nullptr;

    const size_t SAFETY_LIMIT = 2000000;
    size_t counter = 0;

    while(current){
        if (++counter > SAFETY_LIMIT) {
            break;
        }

        nextWagon = current->getNext(); //sonraki vagonu kaydet
        current->setNext(nullptr);
        current->setPrev(nullptr);
        delete current; //mevcut vagonu sil
        current = nextWagon; //sonraki vagona geç
    }


    //pointerı ve toplam ağırluğı sıfırla
    front = nullptr;
    rear = nullptr;
    totalWeight = 0;
}

WagonList::WagonList(WagonList &&other) noexcept
{
    
    // TODO: Implement move constructor.
    // Transfer ownership of 'other' list’s nodes into this list
    // and leave 'other' in an empty but valid state.

    //transfer ownership of 'other' list's nodes into this list
    front = other.front;
    rear = other.rear;
    totalWeight = other.totalWeight;

    //leave 'other' empty
    other.front = nullptr;
    other.rear = nullptr;
    other.totalWeight = 0;
}

WagonList &WagonList::operator=(WagonList &&other) noexcept
{
    // Operation version of the move constructor.
    // TODO: Implement it.
    if(this != &other){
        clear(); //listeyi temizle

        //transfer ownership of 'other' list's nodes into this list
        front = other.front;
        rear = other.rear;
        totalWeight = other.totalWeight;

        //leave 'other' empty
        other.front = nullptr;
        other.rear = nullptr;
        other.totalWeight = 0;
    }
    return *this;
}

//finds and returns a wagon by its ID, returns nullptr if not found
Wagon *WagonList::findById(int id)
{
    // TODO: Find and return the Wagon with given ID.
    // Return nullptr if not found.
    Wagon* current = front;
    while (current)
    {
        if (current->getID() == id)
            return current;
        current = current->getNext();
    }
    return nullptr;
}

// Adds a wagon to the rear of the list without regard to weight ordering
void WagonList::addWagonToRear(Wagon *w)
{
    // TODO: Add a Wagon to the rear (end) of the list.
    // This function does not respect the weight order
    // it inserts to end regardless of the weight
    if (!w) return;

    w->setPrev(rear);
    w->setNext(nullptr);

    if(isEmpty()){
        front = w;
        rear = w;
    }
    else{
        rear->setNext(w);
        rear = w;
    }
    totalWeight += w->getWeight();
}

int WagonList::getTotalWeight() const { return totalWeight; }

bool WagonList::isEmpty() const
{
    // TODO: Return true if the list has no wagons.
    return front == nullptr;
}

//inserts a wagon into the list in descending order of weight
void WagonList::insertSorted(Wagon *wagon)
{
    // TODO: Insert wagon into this list in descending order of weight.

    //liste boşsa
    if (isEmpty()){
        front = wagon;
        rear = wagon;
        wagon->setPrev(nullptr);
        wagon->setNext(nullptr);
    } else {
        Wagon *current = front;

        //currentdan daha hafif ve ona eşit olan ilk vagonun hemen öncesi
        while (current && wagon->getWeight() < current->getWeight()){
            current = current->getNext();
        }

        //başa ekleme-en ağır
        if (current == front) {
            wagon->setNext(front);
            front->setPrev(wagon);
            wagon->setPrev(nullptr);
            front = wagon;
        }
        //sona ekleme-en hafif
        else if (current == nullptr){
            wagon->setPrev(rear);
            wagon->setNext(nullptr);
            rear->setNext(wagon);
            rear = wagon;
        }
        //ortaya ekleme-currentın hemen öncesine ekle
        else{
            wagon->setPrev(current->getPrev());
            wagon->setNext(current);
            current->getPrev()->setNext(wagon);
            current->setPrev(wagon);
        }
    }
    totalWeight += wagon->getWeight();
}

void WagonList::appendList(WagonList &&other)
{
   // TODO: Append another WagonList to this one (merge them).
   // Use move semantics to avoid deep copies. (Double && at the parameter already makes it so)
   // 'other' should end up empty after this operation
   // At merge lists (blocks) will be protected 
   // But the one with heavier wagon at the front will be before the other list

   if (other.isEmpty()) {return;}

   //bu liste boşsa otherın sahipliğini alır
   if (isEmpty()) {
    //*this = std::move(other);
    front = other.front;
    rear = other.rear;
    totalWeight = other.totalWeight;
    

    other.front = nullptr;
    other.rear = nullptr;
    other.totalWeight = 0;
    return;
   }

   else{
    //bunun sonunu otherın başına bağla
    rear->setNext(other.front);
    other.front->setPrev(rear);

    //bu listenin sonunu otherın sonuna taşı
    rear=other.rear;

    totalWeight += other.totalWeight;
    

    //otherı boşalt
    other.front = nullptr;
    other.rear = nullptr;
    other.totalWeight = 0;
   }
}

Wagon *WagonList::detachById(int id)
{
    // TODO: Remove a specific wagon (by ID) from this list and return it.
    // Use: std::cout << "Wagon " << toRemove->id << " detached from Wagon List. " << std::endl;
    // Return nullptr if wagon not found.

    Wagon *toRemove = findById(id);

    if (toRemove == nullptr){
        return nullptr;
    }

    std::cout << "Wagon " << toRemove->id << " detached from Wagon List. " << std::endl;

    //çıkarılan vagonun öncesinindeki vagonun bağlantılarını düzenler
    if (toRemove->getPrev()) {
        toRemove->getPrev()->setNext(toRemove->getNext());
    }
    else { //ilk vagonsa
        front = toRemove->getNext();
    }

    if (toRemove->getNext()) {
        toRemove->getNext()->setPrev(toRemove->getPrev());
    }
    else { //son vagonsa
        rear = toRemove->getPrev();
    }

    //çıkarılan vagonu temizle
    toRemove->setNext(nullptr);
    toRemove->setPrev(nullptr);

    totalWeight -= toRemove->getWeight();

    return toRemove;
}

WagonList WagonList::splitAtById(int id)
{
    WagonList newList; // return-by-value (will be moved automatically)

    // TODO: Split this list into two lists at the wagon with given ID.
    // The wagon with 'id' becomes the start of the new list.
    // Return the new WagonList (move return).
    // If 'id' not found, return an empty list.

    Wagon *splitWagon = findById(id);
    
    //id yoksa boş liste döndürür
    if(!splitWagon) {
        return newList;
    }

    //newListin başı ve sonu
    newList.front = splitWagon;
    newList.rear = rear;

    const size_t SAFETY_LIMIT = 1000000;
    size_t count = 0;

    int rightTotal = 0;
    Wagon *k = splitWagon;
    while (k) {
        rightTotal += k->getWeight();
        k = k->getNext();

        if (++count > SAFETY_LIMIT) {
            newList.front = nullptr;
            newList.rear = nullptr;
            newList.totalWeight = 0;
            return newList;
        }
    }
    newList.totalWeight = rightTotal;

    Wagon *prevNode = splitWagon->getPrev();
    splitWagon->setPrev(nullptr);
    
    if (prevNode) {
        prevNode->setNext(nullptr);
        rear = prevNode;
    } else {
        front = nullptr;
        rear = nullptr;
    }

    totalWeight -= newList.totalWeight;

    return newList; // moved, not copied
}

// Print is already implemented
void WagonList::print() const
{

    std::cout << *this << std::endl;
    return;
}

// << operator is already implemented
std::ostream &operator<<(std::ostream &os, const WagonList &list)
{
    if (list.isEmpty())
        return os;

    Wagon *current = list.front;

    while (current)
    {
        os << "W" << current->getID() << "(" << current->getWeight() << "ton)";
        if (current->getNext())
            os << " - ";
        current = current->getNext();
    }
    return os;
}
