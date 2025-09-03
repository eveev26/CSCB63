/*
 * Our min-heap implementation.
 *
 * Author (starter code): A. Tafliovich.
 */

 #include "minheap.h"
 #include "math.h"
 
 #define ROOT_INDEX 1
 #define NOTHING -1
 
 /*************************************************************************
  ** Suggested helper functions -- part of starter code
  *************************************************************************/
 
 /* Returns True if 'maybeIdx' is a valid index in minheap 'heap', and 'heap'
  * stores an element at that index. Returns False otherwise.
  */
 bool isValidIndex(MinHeap* heap, int maybeIdx) {
        return maybeIdx >= ROOT_INDEX && heap->size >= maybeIdx;
 }
 
 /* Returns the index of the parent of a node at index 'nodeIndex' in minheap
  * 'heap', if such exists.  Returns NOTHING if there is no such parent.
  */
 int parentIdx(MinHeap* heap, int nodeIndex) {
        int parentIndex = (int)floor(nodeIndex / 2);
        if (isValidIndex(heap, parentIndex)) return parentIndex;
        return NOTHING;
 }
 
 /* Returns priority of node at index 'nodeIndex' in minheap 'heap'.
  * Precondition: 'nodeIndex' is a valid index in 'heap'
  *               'heap' is non-empty
  */
 int priorityAt(MinHeap* heap, int nodeIndex) {
        return heap->arr[nodeIndex].priority;
 }
 
 /* Swaps contents of heap->arr[index1] and heap->arr[index2] if both 'index1'
  * and 'index2' are valid indices for minheap 'heap'. Has no effect
  * otherwise.
  */
 void swap(MinHeap* heap, int index1, int index2) {
        if (heap == NULL) return;
        if (!isValidIndex(heap, index1) || !isValidIndex(heap, index2)) return;
 
        HeapNode node1 = heap->arr[index1];
        HeapNode node2 = heap->arr[index2];
 
        heap->arr[index1] = node2;  
        heap->arr[index2] = node1;  
        
        heap->indexMap[node2.id] = index1;  
        heap->indexMap[node1.id] = index2; 
 }
 
 /* Returns the index of the left child of a node at index 'nodeIndex' in
  * minheap 'heap', if such exists.  Returns NOTHING if there is no such left
  * child.
  */
 int leftIdx(MinHeap* heap, int nodeIndex) {
        int leftIndex = 2 * nodeIndex;
        if (isValidIndex(heap, leftIndex)) return leftIndex;
        return NOTHING;
 }
 
 /* Returns the index of the right child of a node at index 'nodeIndex' in
  * minheap 'heap', if such exists.  Returns NOTHING if there is no such right
  * child.
  */
 int rightIdx(MinHeap* heap, int nodeIndex) {
        int rightIndex = 2 * nodeIndex + 1;
        if (isValidIndex(heap, rightIndex)) return rightIndex;
        return NOTHING;
 }
 
 /* Bubbles up the element newly inserted into minheap 'heap' at index
  * 'nodeIndex', if 'nodeIndex' is a valid index for heap. Has no effect
  * otherwise.
  */
 void bubbleUp(MinHeap* heap, int nodeIndex) {
        if (heap == NULL) return;
        if (!isValidIndex(heap, nodeIndex)) return;
 
        int parentIndex = parentIdx(heap, nodeIndex);
        if (parentIndex == NOTHING) return;
 
        if (priorityAt(heap, nodeIndex) < priorityAt(heap, parentIndex)) {
               swap(heap, nodeIndex, parentIndex);
               bubbleUp(heap, parentIndex);
        }
        
 }
 
 /* Bubbles down the element newly inserted into minheap 'heap' at the root,
  * if it exists. Has no effect otherwise.
  */
 void bubbleDown(MinHeap* heap) {
        int i = 1;
        int smallest = 1;
 
        while (true) {
               int leftIndex = leftIdx(heap, i);
               int rightIndex = rightIdx(heap, i);
 
               if (leftIndex != NOTHING && priorityAt(heap, leftIndex) < priorityAt(heap, smallest)) {
                    // printf("swapped left %d %d", i, leftIndex);
                    smallest = leftIndex;
               } 
               
               if (rightIndex != NOTHING && priorityAt(heap, rightIndex) < priorityAt(heap, smallest)) {
                    // printf("swapped right %d %d", i, rightIndex);
                    smallest = rightIndex;
               }
 
               if (i == smallest) break;
               swap(heap, smallest, i);
               i = smallest;
        }
 }
 
 /* Returns node at index 'nodeIndex' in minheap 'heap'.
  * Precondition: 'nodeIndex' is a valid index in 'heap'
  *               'heap' is non-empty
  */
 HeapNode nodeAt(MinHeap* heap, int nodeIndex) {
        return heap->arr[nodeIndex];
 }
 
 /* Returns ID of node at index 'nodeIndex' in minheap 'heap'.
  * Precondition: 'nodeIndex' is a valid index in 'heap'
  *               'heap' is non-empty
  */
 int idAt(MinHeap* heap, int nodeIndex) {
        return heap->arr[nodeIndex].id;
 }
 
 /* Returns index of node with ID 'id' in minheap 'heap'.
  * Precondition: 'id' is a valid ID in 'heap'
  *               'heap' is non-empty
  */
 int indexOf(MinHeap* heap, int id) {
        return heap->indexMap[id];
 }
 
 /*********************************************************************
  * Required functions
  ********************************************************************/
 
 /* Returns the node with minimum priority in minheap 'heap'.
  * Precondition: heap is non-empty
  */
  HeapNode getMin(MinHeap* heap) {
        return heap->arr[ROOT_INDEX];
 }
 
 /* Removes and returns the node with minimum priority in minheap 'heap'.
  * Precondition: heap is non-empty
  */
 HeapNode extractMin(MinHeap* heap) {
        HeapNode minNode = getMin(heap);
 
        int lastIndex = heap->size;
        swap(heap, ROOT_INDEX, lastIndex);
        heap->indexMap[minNode.id] = NOTHING;
        heap->arr[lastIndex].id = NOTHING;
        heap->arr[lastIndex].priority = NOTHING;
 
        heap->size = heap->size - 1;
        bubbleDown(heap);
        return minNode;
 }
 
 /* Inserts a new node with priority 'priority' and ID 'id' into minheap 'heap'.
  * Precondition: 'id' is unique within this minheap
  *               0 <= 'id' < heap->capacity
  *               heap->size < heap->capacity
  */
 void insert(MinHeap* heap, int priority, int id) {
        HeapNode node;
        node.id = id;
        node.priority = priority;
 
        int idx = heap->size + 1;
        heap->arr[idx] = node;
        heap->size = heap->size + 1;
        heap->indexMap[id] = idx;
 
        bubbleUp(heap, idx);
 }
 
 /* Returns priority of the node with ID 'id' in 'heap'.
  * Precondition: 'id' is a valid node ID in 'heap'.
  */
 int getPriority(MinHeap* heap, int id) {
        int idx = indexOf(heap, id);
        return priorityAt(heap, idx);
 }
 
 /* Sets priority of node with ID 'id' in minheap 'heap' to 'newPriority', if
  * such a node exists in 'heap' and its priority is larger than
  * 'newPriority', and returns True. Has no effect and returns False, otherwise.
  * Note: this function bubbles up the node until the heap property is restored.
  */
 bool decreasePriority(MinHeap* heap, int id, int newPriority) {
        if (heap == NULL || heap->indexMap[id] < 0) return false;
        
        int oldIndex = indexOf(heap, id);
        int oldPriority = priorityAt(heap, oldIndex);
        if (oldIndex == NOTHING || newPriority >= oldPriority) {
               return false;
        }
 
        heap->arr[oldIndex].priority = newPriority;
        bubbleUp(heap, oldIndex);
        return true;
 }
 
 /* Returns a newly created empty minheap with initial capacity 'capacity'.
  * Precondition: capacity >= 0
  */
 MinHeap* newHeap(int capacity) {
        MinHeap* heap = (MinHeap*)calloc(1, sizeof(MinHeap));
        heap->size = 0;
        heap->capacity = capacity;
      
        HeapNode* arr = (HeapNode*)calloc(capacity + 1, sizeof(HeapNode));
        heap->arr = arr;
        for (int i = 0; i <= capacity; i++) {
          arr[i].priority = NOTHING;
          arr[i].id = NOTHING;
        }
      
        int* indexMap = (int*)calloc(capacity, sizeof(int));
        heap->indexMap = indexMap;
        for (int i = 0; i < capacity; i++) {
          indexMap[i] = NOTHING;
        }
        
        return heap;
 }
 
 /* Frees all memory allocated for minheap 'heap'.
  */
 void deleteHeap(MinHeap* heap) {
        free(heap->arr);
        free(heap->indexMap);
        free(heap);
 }
 
 /*********************************************************************
  ** Helper function provided in the starter code
  *********************************************************************/
 void printHeap(MinHeap* heap) {
   printf("MinHeap with size: %d\n\tcapacity: %d\n\n", heap->size,
          heap->capacity);
   printf("index: priority [ID]\t ID: index\n");
   for (int i = 0; i < heap->capacity; i++)
     printf("%d: %d [%d]\t\t%d: %d\n", i, priorityAt(heap, i), idAt(heap, i), i,
            indexOf(heap, i));
   printf("%d: %d [%d]\t\t\n", heap->capacity, priorityAt(heap, heap->capacity),
          idAt(heap, heap->capacity));
   printf("\n\n");
 }
 