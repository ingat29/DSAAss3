#include "SMMIterator.h"
#include "SortedMultiMap.h"
#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

SortedMultiMap::SortedMultiMap(Relation r) {//head-(the start) tail-(the end)
	this->r = r;
	this->tail = -1;
	this->head = -1;
	this->arraySize = 0;
	this->capacity = 10;
	this->TElemArray = new TElem[this->capacity];
	this->prevArray = new int[this->capacity];
	this->nextArray = new int[this->capacity];
	for (int i = this->capacity-1; i >= 0; i--) {
		this->freeStack.push(i);
	}

}
void SortedMultiMap::Resize() {
	this->capacity *= 2;
	TElem* tempTElemArray = new TElem[this->capacity];
	int* tempNextArray = new int[this->capacity];
	int* tempPrevArray = new int[this->capacity];

	for (int i = 0; i < this->arraySize; i++) {
		tempTElemArray[i] = this->TElemArray[i];
		tempNextArray[i] = this->nextArray[i];
		tempPrevArray[i] = this->prevArray[i];
	}

	delete[] this->TElemArray;
	delete[] this->nextArray;
	delete[] this->prevArray;

	this->TElemArray = tempTElemArray;
	this->nextArray = tempNextArray;
	this->prevArray = tempPrevArray;

	for (int i = this->arraySize; i < this->capacity; i++) {
		freeStack.push(i);
	}
}

void SortedMultiMap::add(TKey c, TValue v) {
	TElem element(c ,v);

	if (freeStack.empty()) {
		this->Resize();
	}

	int arrayIndex = freeStack.top();

	if (element != NULL_TELEM){
		if (this->arraySize == 0){//is empty
			this->TElemArray[arrayIndex] = element;
			this->nextArray[arrayIndex] = -1;
			this->prevArray[arrayIndex] = -1;
			this->head = arrayIndex;
			this->tail = arrayIndex;
			this->arraySize++;
			this->freeStack.pop();
		}
		else if (this->arraySize == 1) {//has only head (one element)
			this->TElemArray[arrayIndex] = element;
			this->nextArray[arrayIndex] = -1;
			this->prevArray[arrayIndex] = this->head;
			this->nextArray[this->head] = arrayIndex;
			this->tail = arrayIndex;
			this->arraySize++;
			this->freeStack.pop();
		}
		else if (this->r(element.first , this->TElemArray[this->head].first)) {//element would get inserted before head
			this->TElemArray[arrayIndex] = element;
			this->prevArray[arrayIndex] = -1;
			this->nextArray[arrayIndex] = this->head;
			this->prevArray[this->head] = arrayIndex;
			this->head = arrayIndex;
			this->arraySize++;
			this->freeStack.pop();
		}
		else if (this->r(this->TElemArray[this->tail].first,element.first)) {//situation where element would get inserted after tail
			this->TElemArray[arrayIndex] = element;
			this->nextArray[arrayIndex] = -1;
			this->prevArray[arrayIndex] = this->tail;
			this->nextArray[this->tail] = arrayIndex;
			this->arraySize++;
			this->tail = arrayIndex;
			this->freeStack.pop();
		}
		else if (this->arraySize != this->capacity) {//has head , has tail , has size < capacity
			int currentIndex = this->head;
			while (currentIndex != this->tail) {
				if (this->r(this->TElemArray[currentIndex].first,element.first) &&
				this->r(element.first , this->TElemArray[this->nextArray[currentIndex]].first)) {//found insert point
					this->TElemArray[arrayIndex] = element;
					this->nextArray[arrayIndex] = this->nextArray[currentIndex];
					this->prevArray[arrayIndex] = currentIndex;
					this->nextArray[currentIndex] = arrayIndex;
					this->arraySize++;
					this->freeStack.pop();
					break;
				}
				currentIndex = this->nextArray[currentIndex];
			}
		}
	}
}

vector<TValue> SortedMultiMap::search(TKey c) const {
	vector <TValue> result;
	int currentIndex = this->head;
	while (currentIndex != -1) {
		if (this->TElemArray[currentIndex].first == c) {
			result.push_back(TElemArray[currentIndex].second);
		}
		currentIndex= this->nextArray[currentIndex];
	}
	return result;
}

bool SortedMultiMap::remove(TKey c, TValue v) {
	if (this->arraySize != 0) {
		TElem element{c,v};
		if (this->head != this->tail) {
			if (element == NULL_TELEM) return false;
			if (this->TElemArray[this->head] == element) {//head is the element
				this->TElemArray[this->head] = NULL_TELEM;
				this->prevArray[this->nextArray[this->head]] = -1;
				int tempHead = this->head;
				this->head = this->nextArray[this->head];
				this->nextArray[tempHead] = -1;
				this->freeStack.push(tempHead);
				this->arraySize--;
				return true;
			}
			else if (this->TElemArray[this->tail] == element) {//tail is the element
				this->TElemArray[this->tail] = NULL_TELEM;
				this->nextArray[this->prevArray[this->tail]] = -1;
				int tempTail = this->tail;
				this->tail = this->prevArray[this->tail];
				this->prevArray[tempTail] = -1;
				this->freeStack.push(tempTail);
				this->arraySize--;
				return true;
			}
			int currentIndex = this->head;
			while (currentIndex != this->tail) {//element somewhere inbetween
				if (this->TElemArray[currentIndex] == element) {
					this->TElemArray[currentIndex] = NULL_TELEM;
					int tempPrev = this->prevArray[currentIndex];
					int tempNext = this->nextArray[currentIndex];
					this->nextArray[currentIndex] = -1;
					this->prevArray[currentIndex] = -1;
					if (tempPrev != -1)
						this->nextArray[tempPrev] = tempNext;
					if (tempNext != -1)
						this->prevArray[tempNext] = tempPrev;
					this->freeStack.push(currentIndex);
					this->arraySize--;
					return true;
				}
				currentIndex = this->nextArray[currentIndex];
			}
			return false;
		}
		else {
			//only one element in the map

			if (this->TElemArray[this->head] == element){
			this->TElemArray[this->head] = NULL_TELEM;
			this->nextArray[this->head] = -1;
			this->prevArray[this->head] = -1;
			this->freeStack.push(this->head);
			this->head = -1;
			this->tail = -1;
			this->arraySize--;
			return true;
			}
			else return false;
		}
	}
	else
		return false;
}

int SortedMultiMap::size() const {
	return this->arraySize;
}

bool SortedMultiMap::isEmpty() const {
	if (arraySize == 0) return true;
	else return false;
}

SMMIterator SortedMultiMap::iterator() const {
	return SMMIterator(*this);
}

SortedMultiMap::~SortedMultiMap() {
	delete[] this->prevArray;
	delete[] this->nextArray;
	delete[] this->TElemArray;
	this->arraySize = 0;
	this->capacity = 0;
	this->prevArray = nullptr;
	this->nextArray = nullptr;
	this->head = 0;
	this->tail = 0;
	this->r = nullptr;
	while (!freeStack.empty())freeStack.pop();

}
