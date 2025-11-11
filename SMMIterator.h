#pragma once

#include "SortedMultiMap.h"
#include <exception>

class SMMIterator{
	friend class SortedMultiMap;
private:
	//DO NOT CHANGE THIS PART
	const SortedMultiMap& map;
	SMMIterator(const SortedMultiMap& map);
	int currentIndex;
	int counted;
public:
	void first();
	void next();
	bool valid() const;
   	TElem getCurrent() const;
	void JumpBackward(int k);
	int ReturnCounted();
};

