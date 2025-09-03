/*
 * Graph algorithms.
 *
 * Author (of starter code): A. Tafliovich.
 */

 #include <limits.h>

 #include "graph.h"
 #include "minheap.h"
 
 #define NOTHING -1
 #define DEBUG 0
 #define INFINITY INT_MAX
 
 typedef struct records {
   int numVertices;    // total number of vertices in the graph
                       // vertex IDs are 0, 1, ..., numVertices-1
   MinHeap* heap;      // priority queue
   bool* finished;     // finished[id] is true iff vertex id is finished
                       //   i.e. no longer in the PQ
   int* predecessors;  // predecessors[id] is the predecessor of vertex id
   Edge* tree;         // keeps edges for the resulting tree
   int numTreeEdges;   // current number of edges in mst
 } Records;
 
 /*************************************************************************
  ** Suggested helper functions -- part of starter code
  *************************************************************************/
 
 /* Creates, populates, and returns a MinHeap to be used by Prim's and
  * Dijkstra's algorithms on Graph 'graph' starting from vertex with ID
  * 'startVertex'.
  * Precondition: 'startVertex' is valid in 'graph'
  */
 MinHeap* initHeap(Graph* graph, int startVertex) {
   int numVertices = graph -> numVertices;
   MinHeap* heap = newHeap(numVertices);
 
   insert(heap, 0, startVertex);
   
   for (int i = 1; i < numVertices; i++) {
     insert(heap, INFINITY, graph -> vertices[i] -> id);
   }
 
   return heap;
 
 }
 
 /* Creates, populates, and returns all records needed to run Prim's and
  * Dijkstra's algorithms on Graph 'graph' starting from vertex with ID
  * 'startVertex'.
  * Precondition: 'startVertex' is valid in 'graph'
  */
 Records* initRecords(Graph* graph, int startVertex) {
   int numVertices = graph -> numVertices;
   int numTreeEdges = graph -> numEdges;
 
   MinHeap* heap = initHeap(graph, startVertex);
   bool* finished = (bool*)calloc(numVertices, sizeof(bool));
   int* predecessors = (int*)calloc(numVertices, sizeof(int));
   Edge* tree = (Edge*)calloc(numTreeEdges - 1, sizeof(Edge));
 
   for (int i = 0; i < numVertices; i++) {
     finished[i] = false;
     predecessors[i] = i;
   }
 
   for (int i = 0; i < numTreeEdges - 1; i++) {
     tree[i] = *newEdge(-1, -1, 0);
   }
 
   Records* records = (Records*)calloc(1, sizeof(Records));
   records -> numVertices = numVertices;
   records -> heap = heap;
   records -> finished = finished;
   records -> predecessors = predecessors;
   records -> tree = tree;
   records -> numTreeEdges = numTreeEdges;
 
   return records;
 }
 
 /* Returns true iff 'heap' is NULL or is empty. */
 bool isEmpty(MinHeap* heap) {
   if (heap == NULL || heap -> size == 0) return true;
   return false;
 }
 
 /* Add a new edge to records at index ind. */
 void addTreeEdge(Records* records, int ind, int fromVertex, int toVertex,
                  int weight) {
   Edge edge = *newEdge(fromVertex, toVertex, weight);
   records -> tree[ind] = edge;
 }
 
 /* Creates and returns a path from 'vertex' to 'startVertex' from edges
  * in the distance tree 'distTree'.
  */
 EdgeList* makePath(Edge* distTree, int vertex, int startVertex, int numVertices) {
   EdgeList* path = NULL;
   int curr = vertex;
   int* totalWeights = (int*)calloc(numVertices, sizeof(int));
   int weightCount = 0;
   while (curr != startVertex) {
     // printf("new vertex %d %d %d\n",sizeof(distTree), sizeof(distTree[0]), (sizeof(distTree)/sizeof(Edge)));
     for (int i = 0; i < numVertices; i++) {
       // printf("adjlist \n");
       if (distTree[i].toVertex == curr) {
         EdgeList* pathVertex = path;
         while (pathVertex != NULL && pathVertex->next != NULL) {
           pathVertex = pathVertex ->next;
         }
         // printf("%d-%d=%d\n", distTree[i].weight, prevWeight, prevWeight - distTree[i].weight);
         Edge* edge = newEdge(distTree[i].fromVertex, distTree[i].toVertex, distTree[i].weight);
         EdgeList* newPath = newEdgeList(edge, NULL);
         if (pathVertex == NULL) {
           path = newPath;
         } else {
           pathVertex -> next = newPath;
         }
         curr = distTree[i].fromVertex;
         totalWeights[weightCount++] = distTree[i].weight;
         break;
       }
     }
   }
 
   // EdgeList* ptr = path;
   // for (int i = weightCount - 1; i > 0 && ptr != NULL; i--) {
   //   ptr->edge->weight = totalWeights[i] - totalWeights[i - 1];
   //   ptr = ptr->next;
   // }
   return path;
 }
 
 /*************************************************************************
  ** Provided helper functions -- part of starter code to help you debug!
  *************************************************************************/
 void printRecords(Records* records) {
   if (records == NULL) return;
 
   int numVertices = records->numVertices;
   printf("Reporting on algorithm's records on %d vertices...\n", numVertices);
 
   printf("The PQ is:\n");
   printHeap(records->heap);
 
   printf("The finished array is:\n");
   for (int i = 0; i < numVertices; i++)
     printf("\t%d: %d\n", i, records->finished[i]);
 
   printf("The predecessors array is:\n");
   for (int i = 0; i < numVertices; i++)
     printf("\t%d: %d\n", i, records->predecessors[i]);
 
   printf("The TREE edges are:\n");
   for (int i = 0; i < records->numTreeEdges; i++) printEdge(&records->tree[i]);
 
   printf("... done.\n");
 }
 
 /*************************************************************************
  ** Required functions
  *************************************************************************/
 
  /* Runs Prim's algorithm on Graph 'graph' starting from vertex with ID
  * 'startVertex', and return the resulting MST: an array of Edges.
  * Returns NULL is 'startVertex' is not valid in 'graph'.
  * Precondition: 'graph' is connected.
  */
 Edge* getMSTprim(Graph* graph, int startVertex) {
   Records records = *initRecords(graph, startVertex);
   MinHeap* PQ = records.heap;
   int* predecessors = records.predecessors;
   bool* finished = records.finished;
   int idx = 0;
 
   while (!isEmpty(PQ)) {
     HeapNode u = extractMin(PQ);
     finished[u.id] = true;
     if (u.id != startVertex) {
       addTreeEdge(&records, idx, predecessors[u.id], u.id, u.priority);
       idx++;
     }
 
     EdgeList* curr = graph -> vertices[u.id]->adjList;
     while (curr != NULL) {
       int v = curr -> edge -> toVertex;
       int edgeWeight = curr -> edge -> weight;
       if (!finished[v] && edgeWeight < getPriority(PQ, v)) {
         decreasePriority(PQ, v, edgeWeight);
         predecessors[v] = u.id;
       }
       curr = curr -> next;
     }
   }
 
   return records.tree;
 }
 
 /* Runs Dijkstra's algorithm on Graph 'graph' starting from vertex with ID
  * 'startVertex', and return the resulting distance tree: an array of edges.
  * Returns NULL if 'startVertex' is not valid in 'graph'.
  * Precondition: 'graph' is connected.
  */
 Edge* getDistanceTreeDijkstra(Graph* graph, int startVertex) {
   Records records = *initRecords(graph, startVertex);
   MinHeap* PQ = records.heap;
   int* predecessors = records.predecessors;
   bool* finished = records.finished;
   int idx = 0;
   int* distance = (int*)calloc(graph ->numVertices, sizeof(int));
   distance[0] = 0;
 
   while (!isEmpty(PQ)) {
     HeapNode u = extractMin(PQ);
     finished[u.id] = true;
     if (u.id != startVertex) {
       addTreeEdge(&records, idx, predecessors[u.id], u.id, u.priority);
       distance[u.id] = u.priority;
       idx++;
     }
 
     EdgeList* curr = graph -> vertices[u.id]->adjList;
     while (curr != NULL) {
       int v = curr -> edge -> toVertex;
       int edgeWeight = curr -> edge -> weight;
       int distance = u.priority + edgeWeight;
       if (!finished[v] && distance < getPriority(PQ, v)) {
         decreasePriority(PQ, v, distance);
         predecessors[v] = u.id;
       }
       curr = curr -> next;
     }
   }
 
   return records.tree;
 }
 
 /* Creates and returns an array 'paths' of shortest paths from every vertex
  * in the graph to vertex 'startVertex', based on the information in the
  * distance tree 'distTree' produced by Dijkstra's algorithm on a graph with
  * 'numVertices' vertices and with the start vertex 'startVertex'.  paths[id]
  * is the list of edges of the form
  *   [(id -- id_1, w_0), (id_1 -- id_2, w_1), ..., (id_n -- start, w_n)]
  *   where w_0 + w_1 + ... + w_n = distance(id)
  * Returns NULL if 'startVertex' is not valid in 'distTree'.
  */
 EdgeList** getShortestPaths(Edge* distTree, int numVertices, int startVertex) {
   EdgeList** paths = (EdgeList**)calloc(numVertices, sizeof(EdgeList*));
   for (int i = 0; i < numVertices; i++) {
     EdgeList* path = makePath(distTree, i, startVertex, numVertices);
     paths[i] = path;
   }
   return paths;
 }
 