#pragma once

#include <memory>
#include "ArrayStack.h"
#include "StackInterface.h"
#include "QueueInterface.h"
#include "PrecondViolatedExcept.h"

template<class ItemType>
class TwoStackQueue : public QueueInterface<ItemType>
{
	std::shared_ptr<StackInterface<ItemType>> in;
	std::shared_ptr<StackInterface<ItemType>> out;
public:
	TwoStackQueue();
	bool isEmpty() const;
	bool enqueue(const ItemType& e);
	bool dequeue();
	ItemType peekFront() const;
};
#include "TwoStackQueue.cpp"