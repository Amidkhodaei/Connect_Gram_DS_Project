#ifndef MAXHEAP_H
#define MAXHEAP_H
#include <stdexcept>
#include "myvector.h"

using namespace std;

struct FeedNode {
    int postId;
    int authorId;
    time_t publishtime;
    string content;
    double score;
};

class MaxHeap {
    MyVector<FeedNode> heap;

    int parent(int i) { return (i - 1) / 2; }
    int left(int i) { return 2 * i + 1; }
    int right(int i) { return 2 * i + 2; }

    void downToup(int i);
    void upTodown(int i);

public:
    void insert(const FeedNode& node);
    FeedNode extractMax();
    bool empty() const {return heap.empty();}
};



#endif //MAXHEAP_H
