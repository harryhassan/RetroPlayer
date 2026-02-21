#pragma once
#include<iostream>
using namespace std;

template<typename T>
struct dnode
{
	T d;
	dnode<T>* next, * prev;
	dnode(T v = 0) :d(v), next(NULL), prev(NULL) {}
};

template<typename T>
class CDLL
{
	dnode<T>* head, * tail;

public:
	CDLL() :head(NULL), tail(NULL) {}

	CDLL(const CDLL& obj)
	{
		head = tail = NULL;
		if (obj.head == NULL) return;

		dnode<T>* temp = obj.head;
		do
		{
			insertAtEnd(temp->d);
			temp = temp->next;
		} while (temp != obj.head);
	}

	~CDLL()
	{
		while (!isEmpty())
			deleteAtStart();
	}

	bool isEmpty()
	{
		return head == NULL;
	}

	void insertAtStart(T d)
	{
		dnode<T>* n = new dnode<T>(d);
		if (isEmpty())
		{
			head = tail = n;
			head->next = head;
			head->prev = head;
		}
		else
		{
			n->next = head;
			n->prev = tail;
			head->prev = n;
			tail->next = n;
			head = n;
		}
	}

	void insertAtAnyposition(int index, T val)
	{
		if (isEmpty())
		{
			cout << "Linked List is empty:(" << endl;
		}
		else if (index == 1)
		{
			insertAtStart(val);
		}
		else if (index == getLength() + 1)
		{
			insertAtEnd(val);
		}
		else if (index <= getLength() and index > 0)
		{
			dnode<T>* temp = head;
			for (int i = 1; i < index - 1; i++)
			{
				temp = temp->next;
			}
			dnode<T>* n = new dnode<T>(val);
			n->next = temp->next;
			temp->next = n;
			n->prev = temp;
			n->next->prev = n;
		}
		else
		{
			cout << "Position not available in list:(" << endl;
		}
	}

	void insertAtEnd(T d)
	{
		dnode<T>* n = new dnode<T>(d);
		if (isEmpty())
		{
			head = tail = n;
			head->next = head;
			head->prev = head;
		}
		else
		{
			n->prev = tail;
			n->next = head;
			tail->next = n;
			head->prev = n;
			tail = n;
		}
	}

	void deleteAtStart()
	{
		if (head == NULL)
			cout << "List is empty:(" << endl;
		else if (head==tail)
		{
			delete head;
			head = tail = NULL;
		}
		else
		{
			dnode<T>* temp = head;
			head = head->next;
			head->prev = tail;
			tail->next = head;	
			delete temp;
			temp = NULL;
		}
	}

	void deleteAtAnyposition(int index)
	{
		if (isEmpty())
		{
			cout << "Linked List is empty:(" << endl;
		}
		else if (index == 1)
		{
			deleteAtStart();
		}
		else if (index == getLength())
		{
			deleteAtEnd();
		}
		else if (index < getLength() and index > 1)
		{
			dnode<T>* temp = head;
			for (int i = 1; i < index; i++)
				temp = temp->next;

			temp->prev->next = temp->next;
			temp->next->prev = temp->prev;

			delete temp;
		}
		else
			cout << "Position not avalaible in list:(" << endl;
	}

	void deleteAtEnd()
	{

		if (isEmpty())
			cout << "List is empty:(" << endl;
		else if (head == tail) // only one node
		{
			delete head;
			head = tail = NULL;
		}
		else
		{
			dnode<T>* temp = tail;
			tail = tail->prev;
			tail->next = head;
			head->prev = tail;
			delete temp;
		}
	}

	bool searchData(T d)
	{
		if (isEmpty()) return false;

		dnode<T>* temp = head;
		do
		{
			if (temp->d == d) return true;
			temp = temp->next;
		} while (temp != head);

		return false;
	}

	T searchAtPos(int index)
	{
		if (isEmpty())
		{
			cout << "List is empty:(";
			return T();
		}

		int count = 1;
		dnode<T>* temp = head;

		do
		{
			if (count == index)
				return temp->d;

			temp = temp->next;
			count++;	
		} while (temp != head);

		cout << "Value not found in List:(" << endl;
		return T();
	}

	dnode<T>* getHeadAddr()
	{
		return head;
	}

	dnode<T>* getTailAddr()
	{
		return tail;
	}

	int getLength()
	{
		if (isEmpty()) return 0;

		int count = 0;
		dnode<T>* temp = head;
		do
		{
			count++;
			temp = temp->next;
		} while (temp != head);

		return count;
	}

	void displayAtAddr(dnode<T>* obj)
	{
		cout << obj->d << endl;
	}

	void displayForward()
	{
		if (isEmpty())
		{
			cout << "List is Empty:(" << endl;
			return;
		}
		dnode<T>* temp = head;
		do
		{
			cout << temp->d << endl<<endl;
			temp = temp->next;
		} while (temp != head);

		cout << endl;
	}

	void displayRev()
	{
		if (isEmpty())
		{
			cout << "List is Empty:(" << endl;
			return;
		}
		dnode<T>* temp = tail;
		do
		{
			cout << temp->d << "  ";
			temp = temp->prev;
		} while (temp != tail);

		cout << endl;
	}

	int countNodes()
	{
		if (isEmpty())
		{
			return 0;
		}
		int count = 0;
		dnode<T>* temp = head;
		do
		{
			count++;
			temp = temp->next;
		} while (temp != head);

		return count;
	}


};