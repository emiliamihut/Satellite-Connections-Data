#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_NAME_LEN 16
#define MAX_FULL_NAME_LEN 256
#define MAX_CODE_LEN 1001

#define DIE(assertion, call_description)                                       \
	do {                                                                       \
		if (assertion) {                                                       \
			fprintf(stderr, "(%s, %d): ", __FILE__, __LINE__);                 \
			perror(call_description);                                          \
			exit(errno);                                                       \
		}                                                                      \
	} while (0)

// Macros for heap navigation
#define GO_UP(x) (((x) - 1) >> 1)
#define GO_LEFT(x) (((x) << 1) + 1)
#define GO_RIGHT(x) (((x) << 1) + 2)

// Node structure holding satellite info and tree links
typedef struct SatelliteNode {
	int frequency;
	char name[MAX_FULL_NAME_LEN];
	struct SatelliteNode *left;
	struct SatelliteNode *right;
} SatelliteNode;

// Compare nodes by frequency, then by name
int satellite_cmp(const SatelliteNode *sat1, const SatelliteNode *sat2)
{
	if (sat1->frequency < sat2->frequency)
		return -1;
	if (sat1->frequency > sat2->frequency)
		return 1;
	return strcmp(sat1->name, sat2->name); // 0 if equal, negative/positive otherwise
}

// Heap structure for SatelliteNode pointers
typedef struct {
	SatelliteNode **arr;
	int size;
	int capacity;
} heap_t;

// Allocate and initialize heap
heap_t *heap_create()
{
	heap_t *heap = malloc(sizeof(*heap));
	DIE(heap == NULL, "heap malloc");

	heap->capacity = 5; // initial capacity
	heap->size = 0;
	heap->arr = malloc(heap->capacity * sizeof(SatelliteNode *));
	DIE(heap->arr == NULL, "heap arr malloc");

	return heap;
}

// Fix heap upwards after insertion to restore min-heap property
void heap_insert_fix(heap_t *heap, int pos)
{
	int p = GO_UP(pos);
	while (pos > 0 && satellite_cmp(heap->arr[pos], heap->arr[p]) < 0) {
		// Swap child and parent if child smaller
		SatelliteNode *temp = heap->arr[p];
		heap->arr[p] = heap->arr[pos];
		heap->arr[pos] = temp;

		pos = p;
		p = GO_UP(pos);
	}
}

// Insert a node into heap and fix structure
void heap_insert(heap_t *heap, SatelliteNode *node)
{
	if (heap->size == heap->capacity) {
		// Double capacity when full
		heap->capacity *= 2;
		heap->arr = realloc(heap->arr, heap->capacity * sizeof(SatelliteNode *));
		DIE(heap->arr == NULL, "heap arr realloc");
	}
	heap->arr[heap->size] = node; // Add at end
	heap_insert_fix(heap, heap->size); // Fix heap upwards
	heap->size++;
}

// Fix heap downwards after removal to restore min-heap property
void heap_pop_fix(heap_t *heap, int pos)
{
	int smallest = pos;
	int left = GO_LEFT(pos);
	int right = GO_RIGHT(pos);

	if (left < heap->size && satellite_cmp(heap->arr[left], heap->arr[smallest]) < 0)
		smallest = left;
	if (right < heap->size && satellite_cmp(heap->arr[right], heap->arr[smallest]) < 0)
		smallest = right;

	if (smallest != pos) {
		// Swap parent with smaller child
		SatelliteNode *temp = heap->arr[pos];
		heap->arr[pos] = heap->arr[smallest];
		heap->arr[smallest] = temp;
		heap_pop_fix(heap, smallest); // Recurse downwards
	}
}

// Remove the root (smallest) element from heap
void heap_pop(heap_t *heap)
{
	if (heap->size == 0) return; // Empty heap, nothing to pop
	heap->arr[0] = heap->arr[heap->size - 1]; // Move last element to root
	heap->size--;
	heap_pop_fix(heap, 0); // Fix heap downwards
}

// Return the root element (smallest)
SatelliteNode *heap_top(heap_t *heap)
{
	if (heap->size == 0) return NULL;
	return heap->arr[0];
}

// Check if heap is empty
int heap_empty(heap_t *heap)
{
	return heap->size == 0;
}

// Free heap memory
void heap_free(heap_t *heap)
{
	free(heap->arr);
	free(heap);
}

// Create a new leaf node with given frequency and name
SatelliteNode *create_leaf_node(int freq, const char *name)
{
	SatelliteNode *node = malloc(sizeof(SatelliteNode));
	DIE(node == NULL, "malloc satellite node");

	node->frequency = freq;
	strncpy(node->name, name, MAX_NAME_LEN - 1);
	node->name[MAX_NAME_LEN - 1] = '\0';

	node->left = NULL;
	node->right = NULL;

	return node;
}

// Create a parent node by combining two child nodes
SatelliteNode *create_parent_node(SatelliteNode *left, SatelliteNode *right)
{
	SatelliteNode *node = malloc(sizeof(SatelliteNode));
	DIE(node == NULL, "malloc parent node");

	node->frequency = left->frequency + right->frequency;

	// Decide order for concatenation by frequency, then name
	int left_first = 0;
	if (left->frequency < right->frequency)
		left_first = 1;
	else if (left->frequency > right->frequency)
		left_first = 0;
	else
		left_first = (strcmp(left->name, right->name) < 0) ? 1 : 0;

	if (left_first) {
		node->left = left;
		node->right = right;
		strcpy(node->name, left->name);
		strcat(node->name, right->name);
	} else {
		node->left = right;
		node->right = left;
		strcpy(node->name, right->name);
		strcat(node->name, left->name);
	}

	return node;
}

// Node of queue for BFS traversal
typedef struct QueueNode {
	SatelliteNode *node;
	struct QueueNode *next;
} QueueNode;

// Queue structure for BFS
typedef struct {
	QueueNode *front, *rear;
} Queue;

// Initialize empty queue
void init_queue(Queue *q)
{
	q->front = q->rear = NULL;
}

// Check if queue is empty
int is_empty(Queue *q)
{
	return q->front == NULL;
}

// Add node to queue's rear
void enqueue(Queue *q, SatelliteNode *node)
{
	QueueNode *new_node = malloc(sizeof(QueueNode));
	DIE(new_node == NULL, "malloc queue node");
	new_node->node = node;
	new_node->next = NULL;

	if (q->rear == NULL) {
		q->front = q->rear = new_node;
	} else {
		q->rear->next = new_node;
		q->rear = new_node;
	}
}

// Remove node from queue's front
SatelliteNode *dequeue(Queue *q)
{
	if (is_empty(q))
		return NULL;

	QueueNode *temp = q->front;
	SatelliteNode *node = temp->node;
	q->front = q->front->next;
	if (q->front == NULL)
		q->rear = NULL;

	free(temp);
	return node;
}

// Print the tree level by level into file
void print_tree_levels_file(SatelliteNode *root, FILE *fout)
{
	if (!root)
		return;

	Queue q;
	init_queue(&q);
	enqueue(&q, root);

	while (!is_empty(&q)) {
		int level_count = 0;
		QueueNode *temp = q.front;
		while (temp) {
			level_count++;
			temp = temp->next;
		}

		for (int i = 0; i < level_count; i++) {
			SatelliteNode *curr = dequeue(&q);
			fprintf(fout, "%d-%s ", curr->frequency, curr->name);
			if (curr->left)
				enqueue(&q, curr->left);
			if (curr->right)
				enqueue(&q, curr->right);
		}
		fprintf(fout, "\n");
	}
}

// Recursively free entire tree memory
void free_tree(SatelliteNode *node)
{
	if (!node) return;
	free_tree(node->left);
	free_tree(node->right);
	free(node);
}

// Decode binary code string to satellite names and print to file
void decode_and_print(SatelliteNode *root, const char *code, FILE *fout) {
	SatelliteNode *curr = root;
	for (int i = 0; code[i] != '\0'; i++) {
		if (code[i] == '0') {
			curr = curr->left;
		} else if (code[i] == '1') {
			curr = curr->right;
		} else {
			DIE(1, "Invalid char in code");
		}
		DIE(!curr, "Invalid path in code");

		if (curr->left == NULL && curr->right == NULL) { // leaf node
			fprintf(fout, "%s ", curr->name);
			curr = root;
		}
	}
}

// Search tree for satellite by name; optionally build code path in code[]
SatelliteNode *find_node(SatelliteNode *root, const char *target_name, char *code, int depth) {
	if (!root)
		return NULL;

	if (strcmp(root->name, target_name) == 0 && root->left == NULL && root->right == NULL) {
		if (code)
			code[depth] = '\0'; // end code string
		return root;
	}

	if (code) code[depth] = '0';
	SatelliteNode *left_res = find_node(root->left, target_name, code, depth + (code ? 1 : 0));
	if (left_res) return left_res;

	if (code) code[depth] = '1';
	SatelliteNode *right_res = find_node(root->right, target_name, code, depth + (code ? 1 : 0));
	if (right_res) return right_res;

	return NULL;
}

// Find lowest common ancestor (LCA) of two nodes in tree
SatelliteNode *lca_simple(SatelliteNode *root, SatelliteNode *n1, SatelliteNode *n2) {
	if (!root || root == n1 || root == n2)
		return root;

	SatelliteNode *left = lca_simple(root->left, n1, n2);
	SatelliteNode *right = lca_simple(root->right, n1, n2);

	if (left && right)
		return root;
	return left ? left : right;
}

// Find LCA of multiple nodes by repeated pairwise LCA
SatelliteNode *lca_multiple(SatelliteNode *root, SatelliteNode **nodes, int count) {
	if (count == 0) return NULL;
	SatelliteNode *current_lca = nodes[0];
	for (int i = 1; i < count; i++) {
		current_lca = lca_simple(root, current_lca, nodes[i]);
	}
	return current_lca;
}

// Main program entry point
int main(int argc, char *argv[])
{
	DIE(argc != 4, "Usage: ./tema2 [-c1|-c2|-c3|-c4] input_file output_file");

	char *option = argv[1];
	char *input_filename = argv[2];
	char *output_filename = argv[3];

	FILE *fin = fopen(input_filename, "r");
	DIE(fin == NULL, "Failed to open input file");

	FILE *fout = fopen(output_filename, "w");
	DIE(fout == NULL, "Failed to open output file");

	int n;
	fscanf(fin, "%d\n", &n);

	// Insert leaf nodes into heap
	heap_t *heap = heap_create();
	for (int i = 0; i < n; i++) {
		int freq;
		char name[MAX_NAME_LEN];
		fscanf(fin, "%d %15s\n", &freq, name);

		SatelliteNode *node = create_leaf_node(freq, name);
		heap_insert(heap, node);
	}

	// Build tree by combining smallest nodes repeatedly
	while (heap->size > 1) {
		SatelliteNode *sat1 = heap_top(heap);
		heap_pop(heap);
		SatelliteNode *sat2 = heap_top(heap);
		heap_pop(heap);

		SatelliteNode *parent = create_parent_node(sat1, sat2);
		heap_insert(heap, parent);
	}

	SatelliteNode *root = heap_top(heap);

	// Handle command option cases
	if (strcmp(option, "-c1") == 0) {
		// Print tree by levels
		print_tree_levels_file(root, fout);
	} else if (strcmp(option, "-c2") == 0) {
		// Decode and print satellites from binary codes
		int M;
		fscanf(fin, "%d\n", &M);
		char code[MAX_CODE_LEN];
		for (int i = 0; i < M; i++) {
			if (!fgets(code, sizeof(code), fin))
				break;
			code[strcspn(code, "\r\n")] = 0;
			decode_and_print(root, code, fout);
			fprintf(fout, "\n");
		}
	} else if (strcmp(option, "-c3") == 0) {
		// Print code for satellites by name
		int M;
		fscanf(fin, "%d\n", &M);

		char code[MAX_CODE_LEN];
		for (int i = 0; i < M; i++) {
			char sat_name[MAX_NAME_LEN];
			fscanf(fin, "%15s\n", sat_name);

			SatelliteNode *found = find_node(root, sat_name, code, 0);
			DIE(!found, "Satellite not found");

			fprintf(fout, "%s", code);
		}
		fprintf(fout, "\n");
	} else if (strcmp(option, "-c4") == 0) {
		// Find and print lowest common ancestor of satellites
		int M;
		fscanf(fin, "%d\n", &M);
		SatelliteNode **nodes = malloc(M * sizeof(SatelliteNode *));
		DIE(nodes == NULL, "malloc nodes");

		for (int i = 0; i < M; i++) {
			char sat_name[MAX_NAME_LEN];
			fscanf(fin, "%15s\n", sat_name);
			nodes[i] = find_node(root, sat_name, NULL, 0);
			DIE(!nodes[i], "Satellite not found");
		}

		SatelliteNode *ancestor = lca_multiple(root, nodes, M);
		DIE(!ancestor, "lca not found");
		fprintf(fout, "%s\n", ancestor->name);
		free(nodes);
	}

	// Cleanup
	free_tree(root);
	heap_free(heap);
	fclose(fin);
	fclose(fout);

	return 0;
}
