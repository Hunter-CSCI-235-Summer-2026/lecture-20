//  Created by Frank M. Carrano and Timothy M. Henry.
//  Copyright (c) 2017 Pearson Education, Hoboken, New Jersey.

// Listing 14-5.

/** ADT queue: Circular array-based implementation.
 @file ArrayQueue.cpp */

#include "ArrayQueue.h" // Header file

template <class ItemType>
ArrayQueue<ItemType>::ArrayQueue()
    : front(0), back(DEFAULT_CAPACITY - 1), count(0)
{
} // end default constructor

template <class ItemType>
bool ArrayQueue<ItemType>::isEmpty() const
{
    return count == 0;
} // end isEmpty

template <class ItemType>
bool ArrayQueue<ItemType>::isFull() const
{
    return count == DEFAULT_CAPACITY;
} // end isFull

template <class ItemType>
bool ArrayQueue<ItemType>::enqueue(const ItemType &newEntry)
{
    if (isFull())
        return false;
    back = (back + 1) % DEFAULT_CAPACITY;
    items[back] = newEntry;
    ++count;
    return true;
} // end enqueue

template <class ItemType>
bool ArrayQueue<ItemType>::dequeue()
{
    if (isEmpty())
        return false;
    front = (front + 1) % DEFAULT_CAPACITY;
    --count;
    return true;
} // end dequeue

template <class ItemType>
ItemType ArrayQueue<ItemType>::peekFront() const
{
    // Enforce precondition
    if (isEmpty())
        throw PrecondViolatedExcept("peekFront() called with empty queue");

    // Queue is not empty; return front
    return items[front];
} // end peekFront
// End of implementation file.
