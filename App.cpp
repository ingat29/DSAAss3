#include <iostream>

#include "ShortTest.h"
#include "ExtendedTest.h"
//USING DLLA
int main(){
    testAll();
	testExtra();
	std::cout << "Short tests finished!"<< std::endl;

	testAllExtended();
    std::cout<<"Finished SMM Tests!"<<std::endl;
	system("pause");
}
