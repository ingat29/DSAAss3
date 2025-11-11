#include "SMMIterator.h"
#include "SortedMultiMap.h"

SMMIterator::SMMIterator(const SortedMultiMap& d) : map(d){//O(1)
	this->currentIndex = d.head;
	this->counted = 0;
}

void SMMIterator::first(){//O(1)
	this->currentIndex = this->map.head;
	this->counted = 0;
}

void SMMIterator::next() {//O(1)
	if (!this->valid()){
		throw exception();
	}
	else{
		this->currentIndex = this->map.nextArray[this->currentIndex];
		this->counted++;
	}
}

bool SMMIterator::valid() const{//O(1)
	if((this->currentIndex != -1) && (this->currentIndex >=0) && (this->currentIndex < map.capacity) && (this->counted < this->map.size()))return true;
	else return false;
}

TElem SMMIterator::getCurrent() const {//O(1)
	if (this->valid()) {
		return this->map.TElemArray[this->currentIndex];
	}
	else {
		throw exception();
	}
}

void SMMIterator::JumpBackward(int k) {//O(K)
	//Complexity : O(k)
	if (k > this->counted) {
		throw exception();
	}
	else {
		while (k!=0) {
			this->currentIndex = this->map.prevArray[this->currentIndex];
			counted--;
			k--;
		}
	}
}

int SMMIterator::ReturnCounted(){//O(1)
	return this->counted;
}