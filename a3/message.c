
Design and Analysis of Data Structures
Nitanon Rachapradit ▼
Home
 
Grades Summary
a2 
Assignments
 
Submissions
 
Results
Results for a2
Submission filesAnnotations
minheap.cDownload
copy text to clipboard+A-A?
/* 
 * Our min-heap implementation. 
 * 
 * Author (starter code): A. Tafliovich. 
 */  
  
#include "minheap.h"  
  
#define ROOT_INDEX 1  
#define NOTHING -1  
  
/************************************************************************* 
 ** Suggested helper functions -- to help designing your code 
 *************************************************************************/  
  
/* Swaps contents of heap->arr[index1] and heap->arr[index2] if both 'index1' 
 * and 'index2' are valid indices for minheap 'heap'. Has no effect 
 * otherwise. 
 */  
  
  
  
/* Returns True if 'maybeIdx' is a valid index in minheap 'heap', and 'heap' 
 * stores an element at that index. Returns False otherwise. 
 */  
bool isValidIndex(MinHeap *heap, int maybeIdx)  
{  
    return heap->size >= maybeIdx && maybeIdx > 0;  
}  
/* Returns priority of node at index 'nodeIndex' in minheap 'heap'. 
 * Precondition: 'nodeIndex' is a valid index in 'heap' 
 *               'heap' is non-empty 
 */  
int priorityAt(MinHeap *heap, int nodeIndex)  
{  
    if (!isValidIndex(heap, nodeIndex))  
        return NOTHING;  
    return heap->arr[nodeIndex].priority;  
}  
  
/* Returns ID of node at index 'nodeIndex' in minheap 'heap'. 
 * Precondition: 'nodeIndex' is a valid index in 'heap' 
 *               'heap' is non-empty 
 */  
int idAt(MinHeap *heap, int nodeIndex)  
{  
    if (!isValidIndex(heap, nodeIndex))  
        return NOTHING;  
    return heap->arr[nodeIndex].id;  
}  
  
  
void swap(MinHeap *heap, int index1, int index2)  
{  
    HeapNode node1 = heap->arr[index1];  
    HeapNode node2 = heap->arr[index2];  
  
    heap->arr[index1] = node2;  
    heap->arr[index2] = node1;  
  
    heap->indexMap[node2.id] = index1;  
    heap->indexMap[node1.id] = index2;  
}  
  
/* Bubbles up the element newly inserted into minheap 'heap' at index 
 * 'nodeIndex', if 'nodeIndex' is a valid index for heap. Has no effect 
 * otherwise. 
 */  
void bubbleUp(MinHeap *heap, int nodeIndex)  
{  
    if (!isValidIndex(heap, nodeIndex))  
        return;  
    if (!isValidIndex(heap, nodeIndex / 2))  
        return;  
    if (priorityAt(heap, nodeIndex) < priorityAt(heap, nodeIndex / 2))  
    {  
        swap(heap, nodeIndex, nodeIndex / 2);  
        bubbleUp(heap, nodeIndex / 2);  
    }  
}  
  
/* Bubbles down the element newly inserted into minheap 'heap' at the root, 
 * if it exists. Has no effect otherwise. 
 */  
void bubbleDown(MinHeap *heap)  
{  
    int index = 1;  
    while(true)  
    {  
        int leftIndex = index * 2;  
        int rightIndex = index * 2 + 1;  
  
        if (isValidIndex(heap, leftIndex) && priorityAt(heap, leftIndex) < priorityAt(heap, index))  
        {  
            swap(heap, index, leftIndex);  
            index = leftIndex;  
        }  
        if (isValidIndex(heap, rightIndex) && priorityAt(heap, rightIndex) < priorityAt(heap, index))  
        {  
            swap(heap, index, rightIndex);  
            index = rightIndex;  
        }  
        else  
            break;  
    }  
}  
  
/* Returns the index of the left child of a node at index 'nodeIndex' in 
 * minheap 'heap', if such exists.  Returns NOTHING if there is no such left 
 * child. 
 */  
int leftIdx(MinHeap *heap, int nodeIndex);  
  
/* Returns the index of the right child of a node at index 'nodeIndex' in 
 * minheap 'heap', if such exists.  Returns NOTHING if there is no such right 
 * child. 
 */  
int rightIdx(MinHeap *heap, int nodeIndex);  
  
/* Returns the index of the parent of a node at index 'nodeIndex' in minheap 
 * 'heap', if such exists.  Returns NOTHING if there is no such parent. 
 */  
int parentIdx(MinHeap *heap, int nodeIndex)  
{  
    int idx = nodeIndex / 2;  
    if (idx < 1 || idx > heap->capacity)  
        return NOTHING;  
    return idx;  
}  
  
/* Returns node at index 'nodeIndex' in minheap 'heap'. 
 * Precondition: 'nodeIndex' is a valid index in 'heap' 
 *               'heap' is non-empty 
 */  
HeapNode nodeAt(MinHeap *heap, int nodeIndex);  
  
/* Returns index of node with ID 'id' in minheap 'heap'. 
 * Precondition: 'id' is a valid ID in 'heap' 
 *               'heap' is non-empty 
 */  
int indexOf(MinHeap *heap, int id)  
{  
    if (id > heap->size || id < 0)  
        return NOTHING;  
    return heap->indexMap[id];  
}  
  
/********************************************************************* 
 * Required functions 
 ********************************************************************/  
/* Returns the node with minimum priority in minheap 'heap'. 
 * Precondition: heap is non-empty 
 */  
HeapNode getMin(MinHeap *heap)  
{  
    return heap->arr[1];  
}  
  
/* Removes and returns the node with minimum priority in minheap 'heap'. 
 * Precondition: heap is non-empty 
 */  
HeapNode extractMin(MinHeap *heap)  
{  
    HeapNode node = heap->arr[1];  
    swap(heap, 1, heap->size); 
    heap->size--;  
    bubbleDown(heap);  
      
    return node;  
}  
  
/* Inserts a new node with priority 'priority' and ID 'id' into minheap 'heap'. 
 * Precondition: 'id' is unique within this minheap 
 *               0 <= 'id' < heap->capacity 
 *               heap->size < heap->capacity 
 */  
void insert(MinHeap *heap, int priority, int id)  
{  
    HeapNode newNode;  
    newNode.id = id;  
    newNode.priority = priority;  
  
    heap->arr[heap->size + 1] = newNode;  
    heap->indexMap[id] = heap->size + 1;  
    heap->size++;  
  
    bubbleUp(heap, heap->size);  
}  
  
/* Returns priority of the node with ID 'id' in 'heap'. 
 * Precondition: 'id' is a valid node ID in 'heap'. 
 */  
int getPriority(MinHeap *heap, int id)  
{  
    return heap->arr[heap->indexMap[id]].priority;  
}  
  
/* Sets priority of node with ID 'id' in minheap 'heap' to 'newPriority', if 
 * such a node exists in 'heap' and its priority is larger than 
 * 'newPriority', and returns True. Has no effect and returns False, otherwise. 
 * Note: this function bubbles up the node until the heap property is restored. 
 */  
bool decreasePriority(MinHeap *heap, int id, int newPriority)  
{  
    int oldIndex = heap->indexMap[id];  
    int oldPriority = heap->arr[oldIndex].priority;  
  
    if (oldPriority <= newPriority)  
        return false;  
  
    heap->arr[oldIndex].priority = newPriority;  
    bubbleUp(heap, oldIndex);  
    return true;  
}  
  
/* Returns a newly created empty minheap with initial capacity 'capacity'. 
 * Precondition: capacity >= 0 
 */  
MinHeap *newHeap(int capacity)  
{  
    MinHeap *heap = malloc(sizeof(MinHeap));  
    heap->size = 0;  
    heap->capacity = capacity;  
    heap->arr = malloc(sizeof(HeapNode) * (capacity + 1));  
    heap->indexMap = malloc(sizeof(HeapNode) * capacity);  
    return heap;  
}  
  
/* Frees all memory allocated for minheap 'heap'. 
 */  
void deleteHeap(MinHeap *heap)  
{  
    free(heap->arr);  
    free(heap->indexMap);  
    free(heap);  
}  
  
/********************************************************************* 
 ** Helper function provided 
 *********************************************************************/  
// void printHeap(MinHeap* heap) {  
//   printf("MinHeap with size: %d\n\tcapacity: %d\n\n", heap->size,  
//          heap->capacity);  
//   printf("index: priority [ID]\t ID: index\n");  
//   for (int i = 0; i <= heap->capacity; i++)  
//     printf("%d: %d [%d]\t\t%d: %d\n", i, priorityAt(heap, i), idAt(heap, i), i,  
//            indexOf(heap, i));  
//   printf("\n\n");  
// }  
  
void printHeap(MinHeap *heap)  
{  
    printf("MinHeap with size: %d\n\tcapacity: %d\n\n", heap->size,  
           heap->capacity);  
    printf("index: priority [ID]\t ID: index\n");  
    for (int i = 0; i <= heap->capacity; i++)  
        printf("%d: %d [%d]\t\t%d: %d\n", i, priorityAt(heap, i), idAt(heap, i), idAt(heap, i), indexOf(heap, idAt(heap, i)));  
    //   printf("%d: %d [%d]\t\t\n", heap->capacity, priorityAt(heap, heap->capacity),  
    //          idAt(heap, heap->capacity));  
    printf("\n\n");  
}  
MarksSummary
program design
Passable
There is a clear attempt at modularity, but some repeated code, some functions too long, code is not modular and contains many C style errors. Code is documented but not fully.

2.00 / 4
readability and style
Excellent
Code is very readable, consistent variable naming appropriate for C language, consistent good use of whitespace, no commented-out code sections.

2.00 / 2
getMin
1 / 1
extractMin
3.125 / 5
insert
8 / 8
decreasePriority
7.5 / 10