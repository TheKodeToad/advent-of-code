#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

#define NODE_CONNECTIONS 4

typedef struct Node {
	int connection_count;
	struct Node *connections[NODE_CONNECTIONS];
	int val;
} Node;

Node *make_node(Node *nodes, int *node_count, int val) {
	for (int i = 0; i < *node_count; ++i) {
		if (nodes[i].val == val) {
			return &nodes[i];
		}
	}

	Node *result = &nodes[*node_count - 1];
	result->val = val;
	++*node_count;
	return result;
}

void node_asymetrical_connect(Node *node, Node *other) {
	for (int i = 0; i < node->connection_count; ++i) {
		if (node->connections[i] == other) {
			return;
		}
		
	}
	
	assert(node->connection_count < NODE_CONNECTIONS);
	node->connections[node->connection_count++] = other;
}

void node_connect(Node *a, Node *b) {
	node_asymetrical_connect(a, b);
	node_asymetrical_connect(b, a);
}

int main() {
	FILE *input = fopen("input/day6.txt", "r");
	if (input == NULL) {
		fputs("Failed to read input", stderr);
		return EXIT_FAILURE;
	}

	Node nodes[8000];
	int node_count = 0;

	for (;;) {
		char line[64];
		if (fgets(line, sizeof line, input) == NULL) {
			break;
		}

		char *cursor = line;
		
		Node *left = make_node(nodes, &node_count, strtol(cursor, &cursor, 10));
		if (*cursor != '-') {
			fputs("Expected - in connection", stderr);
			return EXIT_FAILURE;
		}
		++cursor;

		do {
			if (*cursor == ',') {
				++cursor;
			}
			Node *right = make_node(nodes, &node_count, strtol(cursor, &cursor, 10));
			node_connect(left, right);
		} while (*cursor == ',');
	}
	if (ferror(input)) {
		fputs("I/O error", stderr);
		return EXIT_FAILURE;
	}


	for (int i = 0; i < node_count; ++i ) {
		Node node = nodes[i];
		if (node.connection_count != 4) {
			continue;
		}
	}
	

}
