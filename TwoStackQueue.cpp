#include "TwoStackQueue.h"

template <class ItemType>
TwoStackQueue<ItemType>::TwoStackQueue()
	: in(std::make_shared<ArrayStack<ItemType>>()),
	out(std::make_shared<ArrayStack<ItemType>>())
{
}

template <class ItemType>
bool TwoStackQueue<ItemType>::isEmpty() const
{
	return in->isEmpty() && out->isEmpty();
}

template <class ItemType>
bool TwoStackQueue<ItemType>::enqueue(const ItemType& newEntry)
{
	return in->push(newEntry);
}

template <class ItemType>
bool TwoStackQueue<ItemType>::dequeue()
{
	// If the queue is empty, there's nothing to dequeue!
	if (isEmpty()) return false;
	// Only refill "out" from "in" when "out" has run dry; this
	// preserves FIFO order and keeps the amortized cost O(1).
	if (out->isEmpty())
	{
		while (!in->isEmpty())
		{
			out->push(in->peek());
			in->pop();
		}
	}
	return out->pop();
}

template <class ItemType>
ItemType TwoStackQueue<ItemType>::peekFront() const
{
	// peekFront must not remove the element, so no pop() here.
	if (out->isEmpty())
	{
		while (!in->isEmpty())
		{
			out->push(in->peek());
			in->pop();
		}
	}
	return out->peek();
}
