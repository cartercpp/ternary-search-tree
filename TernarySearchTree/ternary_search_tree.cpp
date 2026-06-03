#include "ternary_search_tree.hpp"
#include <initializer_list>
#include <string>
#include <string_view>
#include <cstddef>

ternary_search_tree::ternary_search_tree()
	: m_root{ nullptr }, m_size(0)
{
}

ternary_search_tree::ternary_search_tree(std::initializer_list<std::string> words)
	: ternary_search_tree{}
{
	for (const std::string& word : words)
		insert(word);
}

ternary_search_tree::ternary_search_tree(ternary_search_tree&& other) noexcept
	: m_root{ other.m_root }, m_size{ other.m_size }
{
	other.m_root = nullptr;
	other.m_size = 0;
}

ternary_search_tree& ternary_search_tree::operator=(ternary_search_tree&& other) noexcept
{
	if (this != &other)
	{
		clear();

		m_root = other.m_root;
		m_size = other.m_size;

		other.m_root = nullptr;
		other.m_size = 0;
	}

	return *this;
}

ternary_search_tree::~ternary_search_tree()
{
	clear();
}

void ternary_search_tree::insert(std::string_view word)
{
	std::size_t index = 0;

	if (!m_root && !word.empty())
	{
		m_root = new Node;
		m_root->m_char = word[0];
		m_root->m_isEnd = word.size() == 1;
	}

	auto createNode = [&]() {
		Node* node = new Node;
		node->m_char = word[index];
		node->m_isEnd = (index + 1 == word.size());
		return node;
	};

	Node* node = m_root;
	while (index < word.size())
	{
		if (word[index] < node->m_char)
		{
			if (!node->m_left)
				node->m_left = createNode();

			node = node->m_left;
		}
		else if (word[index] > node->m_char)
		{
			if (!node->m_right)
				node->m_right = createNode();

			node = node->m_right;
		}
		else
		{
			++index;

			if (index < word.size())
			{
				if (!node->m_middle)
					node->m_middle = createNode();

				node = node->m_middle;
			}
			else
			{
				node->m_isEnd = true;
				++m_size;
			}
		}
	}
}

ternary_search_tree::Node* ternary_search_tree::FindEndOf(std::string_view word) noexcept
{
	Node* node = m_root;

	std::size_t index = 0;
	while ((index < word.size()) && node)
	{
		if (word[index] < node->m_char)
			node = node->m_left;
		else if (word[index] > node->m_char)
			node = node->m_right;
		else
		{
			++index;

			if (index < word.size())
				node = node->m_middle;
		}
	}

	return node;
}

const ternary_search_tree::Node* ternary_search_tree::FindEndOf(std::string_view word) const noexcept
{
	const Node* node = m_root;

	std::size_t index = 0;
	while ((index < word.size()) && node)
	{
		if (word[index] < node->m_char)
			node = node->m_left;
		else if (word[index] > node->m_char)
			node = node->m_right;
		else
		{
			++index;

			if (index < word.size())
				node = node->m_middle;
		}
	}

	return node;
}

bool ternary_search_tree::contains(std::string_view word) const noexcept
{
	const Node* node = FindEndOf(word);
	return node && node->m_isEnd;
}

void ternary_search_tree::clear()
{
	auto func = [](this const auto& self, Node* node) -> void {
		if (node)
		{
			self(node->m_left);
			self(node->m_middle);
			self(node->m_right);
			delete node;
		}
	};

	func(m_root);
	m_root = nullptr;
	m_size = 0;
}

bool ternary_search_tree::starts_with(std::string_view prefix) const noexcept
{
	const Node* node = FindEndOf(prefix);
	return node && (node->m_left || node->m_middle || node->m_right);
}

std::vector<std::string> ternary_search_tree::keys_with_prefix(std::string_view prefix) const noexcept
{
	std::vector<std::string> output;

	auto func = [&output](this const auto& self, const Node* node, std::string str) -> void {
		if (!node) return;

		self(node->m_left, str);
		str.push_back(node->m_char);

		if (node->m_isEnd) output.push_back(str);
		self(node->m_middle, str);

		str.pop_back();
		self(node->m_right, str);
	};

	const Node* node = FindEndOf(prefix);
	if (node)
	{
		func(node->m_left, std::string{ prefix });
		func(node->m_middle, std::string{ prefix });
		func(node->m_right, std::string{ prefix });
	}

	return output;
}

void ternary_search_tree::remove(std::string_view word)
{
	Node* node = FindEndOf(word);
	if (node && node->m_isEnd)
	{
		node->m_isEnd = false;
		--m_size;
	}
}

std::size_t ternary_search_tree::size() const noexcept
{
	return m_size;
}

bool ternary_search_tree::empty() const noexcept
{
	return m_size == 0;
}