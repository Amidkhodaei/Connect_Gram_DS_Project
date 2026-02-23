#include "MaxHeap.h"

void MaxHeap::downToup(int i) {
    while (i > 0 && heap[parent(i)].score < heap[i].score) {
        swap(heap[i], heap[parent(i)]);
        i = parent(i);
    }
}

void MaxHeap::upTodown(int i) {
    int largest = i;
    int l = left(i);
    int r = right(i);

    if (l < heap.size() && heap[l].score > heap[largest].score)
        largest = l;

    if (r < heap.size() && heap[r].score > heap[largest].score)
        largest = r;

    if (largest != i) {
        swap(heap[i], heap[largest]);
        upTodown(largest);
    }
}

void MaxHeap::insert(const FeedNode &node) {
    heap.push_back(node);
    downToup(heap.size() - 1);
}

FeedNode MaxHeap::extractMax() {
    if (heap.empty())
        throw runtime_error("Heap is empty");

    FeedNode max = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    upTodown(0);
    return max;
}