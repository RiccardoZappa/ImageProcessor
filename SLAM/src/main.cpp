#include <iostream>
#include "mat_gpu.h"
#include "inheritance.h"
#include "template.h"
#include "eigen_tutorial.h"

int main(){

	const int size = 10;

	const int host_a[size]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
	const int host_b[size]{10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
	int host_result[size];

	std::cout << "Launching vector addition kernel..." << std::endl;

	launchVectorAddKernel(host_a, host_b, host_result, size);
	std::cout << 
		"Vector addition result: " << std::endl;

	for (int i = 0; i < size; i++) {
		std::cout << host_a[i] << " + " << host_b[i] << " = " << host_result[i] << "\n";
	}
	auto node = AddNode();
	runNode(node);

	auto nodeTemplate = AddNodeTemplate();
	runNode(nodeTemplate);

	eigenTutorial();


	return 0;
}