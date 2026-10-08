#include "mat_gpu.h"
#include <iostream>
#include <cuda_runtime.h>


__global__ void addKernel(const int* add1, const int* add2, int* result, int size) {
	int index = blockIdx.x * blockDim.x + threadIdx.x;
	if (index < size) {
		result[index] = add1[index] + add2[index];
	}
}

void launchVectorAddKernel(const int* host_a, const int* host_b, int* host_result, int size) {
	int* dev_a = nullptr;
	int* dev_b = nullptr;
	int* dev_result = nullptr;

	cudaError_t mallocErr = cudaMalloc((void**)&dev_a, size * sizeof(int));
	if (mallocErr != cudaSuccess) {
		std::cout << "Malloc Error Code: " << (int)mallocErr << std::endl;
	}
	cudaMalloc((void**)&dev_b, size * sizeof(int));
	cudaMalloc((void**)&dev_result, size * sizeof(int));


	cudaMemcpy(dev_a, host_a, size * sizeof(int), cudaMemcpyHostToDevice);
	cudaMemcpy(dev_b, host_b, size * sizeof(int), cudaMemcpyHostToDevice);

	int  threadsPerBlock = size;
	int blocksPerGrid = 1;
	addKernel << <blocksPerGrid, threadsPerBlock >> > (dev_a, dev_b, dev_result, size);

	cudaError_t kernelErr = cudaGetLastError();
	if (kernelErr != cudaSuccess) {
		std::cout << "Kernel Error Code: " << (int)kernelErr << std::endl;
	}

	cudaDeviceSynchronize();

	cudaError_t copyErr = cudaMemcpy(host_result, dev_result, size * sizeof(int), cudaMemcpyDeviceToHost);
	if (copyErr != cudaSuccess) {
		std::cout << "Copy Error Code: " << (int)copyErr << std::endl;
	}

	cudaFree(dev_a);
	cudaFree(dev_b);
	cudaFree(dev_result);
}