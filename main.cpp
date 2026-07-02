#include "TwoStackQueue.h"

int main()
{
    auto charQueue = TwoStackQueue<char>();
    charQueue.enqueue('A');
    charQueue.enqueue('B');
    charQueue.dequeue();
    charQueue.enqueue('C');
    return 0;
}