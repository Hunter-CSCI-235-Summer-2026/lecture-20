template<class ItemType>
LinkedList<ItemType>::LinkedList() : headPtr(nullptr), itemCount(0)
{
} // end default constructor

template<class ItemType>
LinkedList<ItemType>::~LinkedList()
{
	clear();
} // end destructor

template<class ItemType>
bool LinkedList<ItemType>::isEmpty() const
{
	return !headPtr;
}

template<class ItemType>
void LinkedList<ItemType>::clear()
{
	while (!isEmpty())
		remove(1);
} // end clear

template<class ItemType>
int LinkedList<ItemType>::getLength() const
{
	return itemCount;
}

template<class ItemType>
ItemType LinkedList<ItemType>::getEntry(int position) const
	noexcept(false)
{
	// Enforce precondition
	bool ableToGet = (position >= 1) && (position <= itemCount);
	if (ableToGet)
	{
		auto nodePtr = getNodeAt(position);
		return nodePtr->getItem();
	}
	else
	{
		std::string message = "getEntry() called with an empty list or ";
		message = message + "invalid position.";
		throw(PrecondViolatedExcept(message));
	} // end if
} // end getEntry

template<class ItemType>
std::shared_ptr<Node<ItemType>> LinkedList<ItemType>::getNodeAt(int position) const
{
	// Debugging check of precondition
	assert( (position >= 1) && (position <= itemCount) );
	
	// Count from the beginning of the chain
	auto curPtr = headPtr;
	for (int skip = 1; skip < position; skip++)
		curPtr = curPtr->getNext();
		
	return curPtr;
}  // end getNodeAt

template<class ItemType>
bool LinkedList<ItemType>::insert(int newPosition, const ItemType& newEntry)
{
	if (newPosition == 1)
	{
		auto newNode = std::make_shared<Node<ItemType>>(newEntry, headPtr);
		headPtr = newNode;
		// Don't forget to increase the item count!
		itemCount++;
		return true;
	}
	else
	{
		/* We don't go for currentPtr directly here in case we're adding to the end of the list.
		 * In that case, getNodeAt(newPosition) wouldn't be able to find a node at newPosition because
		 * there isn't one yet!
		 */
		auto previousPtr = getNodeAt(newPosition - 1);
		auto newNode = std::make_shared<Node<ItemType>>(newEntry, previousPtr->getNext());
		previousPtr->setNext(newNode);
		// Don't forget to increase the item count!
		itemCount++;
		return true;
	}
	return false;
}

template<class ItemType>
bool LinkedList<ItemType>::remove(int position)
{
	bool ableToRemove = (position >= 1) && (position <= itemCount);
	if (ableToRemove)
	{
		std::shared_ptr<Node<ItemType>> curPtr = nullptr;
		if (position == 1)
		{
			// Remove the first node in the chain
			curPtr = headPtr; // Save pointer to node
			headPtr = headPtr->getNext();
		}
		else
		{
			// Find node that is before the one to remove
			std::shared_ptr<Node<ItemType>> prevPtr = getNodeAt(position - 1);
			
			// Point to node to remove
			curPtr = prevPtr->getNext();
			
			// Disconnect indicated node from chain by connecting the
			// prior node with the one after
			prevPtr->setNext(curPtr->getNext());
		} // end if
		
		// Return node to system
		curPtr->setNext(nullptr);
		delete curPtr;
		curPtr = nullptr;
		itemCount--; // Decrease count of entries
	} // end if
	
	return ableToRemove;
} // end remove

template<class ItemType>
ItemType LinkedList<ItemType>::replace(int position, const ItemType& newEntry) noexcept(false)
{
	return ItemType();
}
