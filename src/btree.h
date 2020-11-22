#include<iostream>
#include<string>
#include<sstream>
#include<fstream>
#include<climits>
// int MAX; //size of each node
class BPTree; //self explanatory classes
class Node
{
	bool IS_LEAF;
	int *key, size, *row;
	Node** ptr;
	friend class BPTree;
public:
	Node(int);
};
class BPTree
{
	int MAX;
	Node *root;
	void insertInternal(int, int, Node*,Node*);
	void removeInternal(int,Node*,Node*);
	Node* findParent(Node*,Node*);
public:
	// int MAX;
	BPTree(int);
	int search(int);
	void insert(int,int);
	void remove(int);
	void display(Node*);
	Node* getRoot();
	void cleanUp(Node*);
	~BPTree();
};
