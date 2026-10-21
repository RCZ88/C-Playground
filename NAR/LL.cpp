typedef struct Node{
	int val;
	Node *front;
	Node *back;
}Node;

typedef struct LinkedList{
	Node *head;
	Node *tail;
	int length;	
}LinkedList;

Node *initNode(int val){
	Node *node = malloc(sizeof(node));
	*node = (Node){
		.val = val,
		.front = NULL,
		.back = NULL,
	};
	return node;
}

LinkedList *initLinkedList(int val){
	Node *start = initNode(val);
	LinkedList ll = (LinkedList){
		.head = start,
		.tail = start,
		.length = 1
	};
	return *ll;
}

void *push(int val, LinkedList *ll){
	Node *newNode = initNode(val);
	ll->tail->front = newNode;
	newNode->back = ll->tail;
	ll->length++;
}

void *pop(LinkedList *ll){
	ll->tail->back->front = NULL;
	free(ll->tail);
	ll->length--;
}

Node *getNodeAtIndex(int i, LinkedList *ll){
	if(i < 0 || i > ll->length || ll == NULL){
		return;
	}
	
	Node *ptr = ll->head;
	
	int count = 0;
	while(count++ != i){
		ptr = ptr->front;
	}
	
	return ptr;
}


