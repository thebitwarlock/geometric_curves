#include <iostream>
#include <vector>
#include "TaskSolution.h"

int main()
{
	try
	{
		pointsAndDirivativs();
	}
	catch (const std::exception& e)
	{
		std::cout << e.what();
	}
	
}
