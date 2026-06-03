#pragma once

#include <initializer_list>
#include <vector>
#include <string>
#include <string_view>
#include <cstddef>

class ternary_search_tree
{
public:

	// CONSTRUCTORS & STUFF

	ternary_search_tree();
	ternary_search_tree(std::initializer_list<std::string>);
	ternary_search_tree(ternary_search_tree&&) noexcept;
	ternary_search_tree& operator=(ternary_search_tree&&) noexcept;
	~ternary_search_tree();

	ternary_search_tree(const ternary_search_tree&) = delete;
	ternary_search_tree& operator=(const ternary_search_tree&) = delete;

	// METHODS

	void insert(std::string_view);
	bool contains(std::string_view) const noexcept;
	bool starts_with(std::string_view) const noexcept;
	std::vector<std::string> keys_with_prefix(std::string_view) const noexcept;
	
	void remove(std::string_view);
	void clear();
	std::size_t size() const noexcept;
	bool empty() const noexcept;

private:

	struct Node
	{
		char m_char;
		bool m_isEnd;
		Node* m_left = nullptr;
		Node* m_middle = nullptr;
		Node* m_right = nullptr;
	};

	Node* FindEndOf(std::string_view) noexcept;
	const Node* FindEndOf(std::string_view) const noexcept;
	
	Node* m_root;
	std::size_t m_size;
};