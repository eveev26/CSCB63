/*
 * Our min-heap implementation.
 *
 * Author (starter code): A. Tafliovich.
 */

#include "minheap.h"
#include "math.h"
#include <string.h>


#define ROOT_INDEX 1
#define NOTHING -1
#define MAX_LIMIT 1024

/*************************************************************************
 ** Suggested helper functions -- to help designing your code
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
       int parent_idx = (int) floor(nodeIndex/2);
       if (isValidIndex(heap, parent_idx)) return parent_idx;
       return NOTHING;
}

/* Returns the index of the left child of a node at index 'nodeIndex' in
 * minheap 'heap', if such exists.  Returns NOTHING if there is no such left
 * child.
 */
int leftIdx(MinHeap* heap, int nodeIndex) {
       int left_idx = 2 * nodeIndex;
       if (isValidIndex(heap, left_idx)) return left_idx;
       return NOTHING;
}

/* Returns the index of the right child of a node at index 'nodeIndex' in
 * minheap 'heap', if such exists.  Returns NOTHING if there is no such right
 * child.
 */
int rightIdx(MinHeap* heap, int nodeIndex) {
       int right_idx = 2 * nodeIndex + 1;
       if (isValidIndex(heap, right_idx)) return right_idx;
       return NOTHING;
}

/* Returns node at index 'nodeIndex' in minheap 'heap'.
 * Precondition: 'nodeIndex' is a valid index in 'heap'
 *               'heap' is non-empty
 */
HeapNode nodeAt(MinHeap* heap, int nodeIndex) {
       return heap->arr[nodeIndex];
}

/* Returns priority of node at index 'nodeIndex' in minheap 'heap'.
 * Precondition: 'nodeIndex' is a valid index in 'heap'
 *               'heap' is non-empty
 */
int priorityAt(MinHeap* heap, int nodeIndex) {
       return heap->arr[nodeIndex].priority;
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

/* Swaps contents of heap->arr[index1] and heap->arr[index2] if both 'index1'
 * and 'index2' are valid indices for minheap 'heap'. Has no effect
 * otherwise.
 */
void swap(MinHeap* heap, int index1, int index2) {
       if (heap == NULL) return;
       if (!isValidIndex(heap, index1) || !isValidIndex(heap, index2)) return;

       HeapNode node_1 = heap->arr[index1];
       HeapNode node_2 = heap->arr[index2];

       heap->indexMap[node_1.id] = index2;
       heap->arr[index1] = heap->arr[index2];
       heap->arr[index2] = node_1;
       heap->indexMap[node_2.id] = index1;
}

/* Bubbles up the element newly inserted into minheap 'heap' at index
 * 'nodeIndex', if 'nodeIndex' is a valid index for heap. Has no effect
 * otherwise.
 */

void bubbleUp(MinHeap* heap, int nodeIndex) {
       if (heap == NULL) return;
       if (!isValidIndex(heap, nodeIndex)) return;

       int parent_idx = parentIdx(heap, nodeIndex);
       HeapNode current = heap->arr[nodeIndex];
       HeapNode parent = current;
       if (parent_idx != NOTHING) parent = heap->arr[parent_idx];

       while (parent.priority > current.priority && nodeIndex != ROOT_INDEX) {
              swap(heap, nodeIndex, parent_idx);
              nodeIndex = parent_idx;
              parent_idx = parentIdx(heap, nodeIndex);
              current = heap->arr[nodeIndex];
              parent = current;
              if (parent_idx != NOTHING) parent = heap->arr[parent_idx];
       }
}

/* Bubbles down the element newly inserted into minheap 'heap' at the root,
 * if it exists. Has no effect otherwise.
 */

void bubbleDown(MinHeap* heap) {
       if (heap == NULL || heap->size < ROOT_INDEX) return;
       int i = ROOT_INDEX;
       int left = leftIdx(heap, i);
       int right = rightIdx(heap, i);
       if (left == NOTHING && right == NOTHING) return;

       HeapNode current = heap->arr[i];
       HeapNode child_1 = current;
       HeapNode child_2 = current;
       if (left != NOTHING) child_1 = heap->arr[left];
       if (right != NOTHING) child_2 = heap->arr[right];

       while ((left != NOTHING && current.priority > child_1.priority) || 
              (right != NOTHING && current.priority > child_2.priority)) {
              if (left != NOTHING && (right == NOTHING || child_1.priority < child_2.priority)) {
                     swap(heap, i, left);
                     i = left;
              } else if (right != NOTHING) {
                     swap(heap, i, right);
                     i = right;
              }

              current = heap->arr[i];
              left = leftIdx(heap, i);
              right = rightIdx(heap, i);
              child_1 = current;
              child_2 = current;
              if (left != NOTHING) child_1 = heap->arr[left];
              if (right != NOTHING) child_2 = heap->arr[right];
              
              if (left == NOTHING && right == NOTHING) break;
       }

}

/*********************************************************************
 * Required functions
 ********************************************************************/

HeapNode getMin(MinHeap* heap) {
       return heap->arr[ROOT_INDEX];
}

HeapNode extractMin(MinHeap* heap) {
       HeapNode min_node = getMin(heap);
       int last_idx = heap->size;
       swap(heap, ROOT_INDEX, last_idx);
       heap -> indexMap[min_node.id] = NOTHING;
       heap -> arr[last_idx].id = NOTHING;
       heap -> arr[last_idx].priority = NOTHING;
       heap->size = heap->size - 1;
       bubbleDown(heap);
       return min_node;
}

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

int getPriority(MinHeap* heap, int id) {
       int idx = indexOf(heap, id);
       return priorityAt(heap, idx);
}

bool decreasePriority(MinHeap* heap, int id, int newPriority) {
       if (heap == NULL || id >= MAX_LIMIT || heap->indexMap[id] < 0) return false;
       int idx = indexOf(heap, id);

       if (idx == NOTHING || newPriority >= heap->arr[idx].priority) {
              return false;
       }

       heap->arr[idx].priority = newPriority;
       bubbleUp(heap, idx);
       return true;
}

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

       int* indexMap = (int*)calloc(MAX_LIMIT, sizeof(int));
       heap->indexMap = indexMap;
       memset(indexMap, NOTHING, MAX_LIMIT * sizeof(int));

       return heap;
}

void deleteHeap(MinHeap* heap) {
       free(heap->arr);
       free(heap->indexMap);
       free(heap);
}


/*********************************************************************
 ** Helper function provided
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
