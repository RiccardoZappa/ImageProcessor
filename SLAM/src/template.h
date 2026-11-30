#pragma once
#include <iostream>

template <typename Derived>
class MathNodeTemplate
{
public:
	MathNodeTemplate() = default;

	virtual ~MathNodeTemplate() = default;
	void process()
	{
		static_cast<Derived*>(this)->processImpl();
	}
};

class AddNodeTemplate : public MathNodeTemplate<AddNodeTemplate>
{
public:
	AddNodeTemplate() = default;

	void processImpl()
	{
		int a = 5;
		int b = 10;
		std::cout << "Addition result: " << a + b << std::endl;
	};
};

template <typename t>
void runNode(MathNodeTemplate<t>& node)
{
	node.process();
}
