#pragma once
#include <string>
#include <stack>

using namespace std;

struct Ticket {
	int id;
	string title;
	string description;
	string priority;
	bool resolved;
	Ticket* next;

	Ticket(int _id, string _title, string _desc, string _prio) {
		id = _id;
		title = _title;
		description = _desc;
		priority = _prio;
		resolved = false;
		next = nullptr;
	}
};

struct UndoAction {
	string actionType; // "add", "delete", "resolve"
	Ticket* ticket;
};

class TicketSystem {
public:
	Ticket* head;
	stack<UndoAction> undoStack;
	stack<Ticket*> resolvedHistory;

	TicketSystem() {
		head = nullptr;
	}

	~TicketSystem() {
		Ticket* curr = head;
		while (curr) {
			Ticket* temp = curr;
			curr = curr->next;
			delete temp;
		}
	}

	bool isDuplicateID(int id) {
		Ticket* curr = head;
		while (curr) {
			if (curr->id == id) return true;
			curr = curr->next;
		}
		return false;
	}

	void addTicket(int id, string title, string desc, string priority) {
		Ticket* newTicket = new Ticket(id, title, desc, priority);

		// Insert sorted by priority: High > Medium > Low
		if (head == nullptr || getPriorityValue(priority) > getPriorityValue(head->priority)) {
			newTicket->next = head;
			head = newTicket;
		}
		else {
			Ticket* curr = head;
			while (curr->next && getPriorityValue(priority) <= getPriorityValue(curr->next->priority)) {
				curr = curr->next;
			}
			newTicket->next = curr->next;
			curr->next = newTicket;
		}

		UndoAction action;
		action.actionType = "add";
		action.ticket = newTicket;
		undoStack.push(action);
	}

	Ticket* searchTicket(int id) {
		Ticket* curr = head;
		while (curr) {
			if (curr->id == id) return curr;
			curr = curr->next;
		}
		return nullptr;
	}

	void resolveTicket(int id) {
		Ticket* t = searchTicket(id);
		if (t) {
			t->resolved = true;
			resolvedHistory.push(t);

			UndoAction action;
			action.actionType = "resolve";
			action.ticket = t;
			undoStack.push(action);
		}
	}

	void deleteTicket(int id) {
		if (!head) return;

		Ticket* toDelete = nullptr;

		if (head->id == id) {
			toDelete = head;
			head = head->next;
		}
		else {
			Ticket* curr = head;
			while (curr->next && curr->next->id != id) {
				curr = curr->next;
			}
			if (curr->next) {
				toDelete = curr->next;
				curr->next = toDelete->next;
			}
		}

		if (toDelete) {
			toDelete->next = nullptr;
			UndoAction action;
			action.actionType = "delete";
			action.ticket = toDelete;
			undoStack.push(action);
		}
	}

	void undoLastAction() {
		if (undoStack.empty()) return;

		UndoAction action = undoStack.top();
		undoStack.pop();

		if (action.actionType == "add") {
			// Undo add = delete the ticket
			deleteTicketDirect(action.ticket->id);
		}
		else if (action.actionType == "delete") {
			// Undo delete = re-add the ticket
			action.ticket->next = head;
			head = action.ticket;
		}
		else if (action.actionType == "resolve") {
			// Undo resolve = mark as unresolved
			action.ticket->resolved = false;
			if (!resolvedHistory.empty()) {
				resolvedHistory.pop();
			}
		}
	}

private:
	int getPriorityValue(string p) {
		if (p == "High") return 3;
		if (p == "Medium") return 2;
		return 1;
	}

	void deleteTicketDirect(int id) {
		if (!head) return;

		if (head->id == id) {
			Ticket* temp = head;
			head = head->next;
			delete temp;
			return;
		}

		Ticket* curr = head;
		while (curr->next && curr->next->id != id) {
			curr = curr->next;
		}
		if (curr->next) {
			Ticket* temp = curr->next;
			curr->next = temp->next;
			delete temp;
		}
	}
};
