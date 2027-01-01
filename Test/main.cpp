#include "ECSTest.h"

int main()
{
	ECSTests::create();

	ITestClass::runAll();

	return 0;
}