#include <stdlib.h>
#include "doubly_linked_list.h"


static Node* create_node(void* data)
{
	Node* node = (Node*)malloc(sizeof(Node));
	if (node == NULL)
		return NULL;

	node->key = 0;
	node->data = data;
	node->next = NULL;
	node->prev = NULL;

	return node;
}

void list_free_node(Node* node)
{
	free(node);
}

DoublyLinkedList* list_create(void)
{
	DoublyLinkedList* list = (DoublyLinkedList*)malloc(sizeof(DoublyLinkedList));
	if (list == NULL)
		return NULL;

	list->head = NULL;
	list->tail = NULL;
	list->size = 0;

	return list;
}

static Node* push_node_to_front(DoublyLinkedList* list, Node* node)
{
	if (list == NULL || node == NULL)
		return NULL;

	node->next = list->head;
	node->prev = NULL;
	list->head = node;

	if (node->next != NULL)
		node->next->prev = node;
	else
		list->tail = node;

	list->size++;

	return node;
}

Node* list_push_front(DoublyLinkedList* list, void* data)
{
	if (list == NULL)
		return NULL;

	Node* node = create_node(data);
	if (node == NULL)
		return NULL;

	return push_node_to_front(list, node);
}

Node* list_remove(DoublyLinkedList* list, Node* node)
{
	if (list == NULL || list->size == 0 || node == NULL)
		return NULL;

	if (list->head == node && list->tail == node) // one node only
	{
		list->head = NULL;
		list->tail = NULL;
		node->prev = NULL;
		node->next = NULL;
	}
	else if (list->head == node) // first node
	{
		list->head = node->next;
		node->next->prev = NULL;
		node->next = NULL;
	}
	else if (list->tail == node) // last node
	{
		list->tail = node->prev;
		node->prev->next = NULL;
		node->prev = NULL;
	}
	else
	{
		Node* prev = node->prev;
		Node* next = node->next;

		prev->next = next;
		next->prev = prev;

		node->prev = NULL;
		node->next = NULL;
	}

	list->size--;

	return node;
}

Node* list_pop_back(DoublyLinkedList* list)
{
	if (list == NULL || list->size == 0)
		return NULL;

	return list_remove(list, list->tail);
}

Node* list_move_to_front(DoublyLinkedList* list, Node* node)
{
	if (list == NULL || list->size == 0 || node == NULL)
		return NULL;

	if (list->head == node) // already the most recently used
		return node;

	Node* tmp_node = list_remove(list, node);

	if (tmp_node == NULL)
		return NULL;

	return push_node_to_front(list, tmp_node);
}

void list_destroy(DoublyLinkedList* list)
{
	if (list == NULL)
		return;

	Node* p = list->head;

	while (p != NULL)
	{
		Node* tmp_p = p->next;
		list_free_node(p);
		p = tmp_p;
	}

	free(list);
}
