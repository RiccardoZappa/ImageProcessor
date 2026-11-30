#pragma once

#include <iostream>

class MathNode
{
public:
	MathNode() = default;
	
	virtual ~MathNode() = default;

	virtual void process() = 0;
};

class AddNode : public MathNode
{
public:
	AddNode() = default;

	void process() override
	{
		int a = 5;
		int b = 10;

		std::cout << "Addition result: " << a + b << std::endl;
	};
};

void runNode(MathNode& node)
{
	node.process();
}