#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <stdlib.h>


typedef struct Node Node;

struct Node
{
	int key;
	void* data;
	Node* prev;
	Node* next;

};


typedef struct DoublyLinkedList
{
	Node* head;
	Node* tail;
	size_t size;

}DoublyLinkedList;


DoublyLinkedList* list_create(void);
Node* list_push_front(DoublyLinkedList* list, void* data);
Node* list_remove(DoublyLinkedList* list, Node* node);
Node* list_pop_back(DoublyLinkedList* list);
Node* list_move_to_front(DoublyLinkedList* list, Node* node);
void list_free_node(Node* node);   /* frees a node that was removed from the list */
void list_destroy(DoublyLinkedList* list);


#endif /* DOUBLY_LINKED_LIST_H */
