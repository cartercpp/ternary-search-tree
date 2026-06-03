#include <iostream>
#include "ternary_search_tree.hpp"

int main()
{
	ternary_search_tree tree{ "123", "1234", "12345" };
	std::cout << tree.contains("123");
	std::cout << tree.contains("1234");
	std::cout << tree.contains("12345");
}