#include <cstdlib>
#include <iostream>
#include <stack.hpp>

int main() {
	Stack<TaggedUnion<int, float, char>> stack;

	for (;;) {
		int option;
		std::cout << "choose an option\n1. push to stack\n2. pop from stack\n3. peek top element\n4. exit\n";

		std::cin >> option;
		std::cout << option << "\n";

		switch(option) {
			case 1:
			{
				std::cout << "enter the value to push: ";

				std::string input;
				std::cin >> input;

				try {
					stack.push(TaggedUnion<int, float, char>(std::stoi(input)));
					continue;
				} catch (std::exception exception) {}

				try {
					stack.push(TaggedUnion<int, float, char>(std::stof(input)));
					continue;
				} catch (std::exception exception) {}
				
				stack.push(TaggedUnion<int, float, char>(input[0]));

				break;
			}
			case 2:
			{
				auto value = stack.pop();
				if (value.compare_type<int>()) {
					std::cout << "popped an integer: " << (int) value << "\n";
				} else if (value.compare_type<float>()) {
					std::cout << "popped a float: " << (float) value << "\n";
				} else if (value.compare_type<char>()) {
					std::cout << "popped a char: " << (char) value << "\n";
				}
				break;
			}
			case 3:
			{
				auto value = stack.peek();
				if (value.compare_type<int>()) {
					std::cout << "top of stack is an integer: " << (int) value << "\n";
				} else if (value.compare_type<float>()) {
					std::cout << "top of stack is a float: " << (float) value << "\n";
				} else if (value.compare_type<char>()) {
					std::cout << "top of stack is a char: " << (char) value << "\n";
				}
				break;
			}
			case 4:
			{
				return EXIT_SUCCESS;
				break;
			}
			default:
			{
				break;
			}
		}
	}
	return EXIT_SUCCESS;
}
