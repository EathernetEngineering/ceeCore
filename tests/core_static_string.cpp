/*
 * ceeCore
 * Copyright (C) 2026 Chloe Eather
 *
 * This program is free software: you can redistribute it and/or modify it under the
 * terms of the GNU General Public License as published by the Free Software
 * Foundation, either version 3 of the License, or (at your option) any later
 * version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include <cee/core/staticString.h>

#include <gtest/gtest.h>

using namespace std::string_view_literals;
using cee::core::StaticString;

TEST(StaticString, Construction) {
	std::string_view a8 = "aaaaaaaa";
	StaticString<32> defaultConstruct;
	EXPECT_TRUE(defaultConstruct.length() == 0);

	StaticString<32> charLenConstruct(8, 'a');
	EXPECT_STREQ(a8.data(), charLenConstruct.c_str());
	EXPECT_EQ(charLenConstruct.size(), 8);

	StaticString<32> iteratorConstruct(charLenConstruct.begin(), charLenConstruct.end());
	EXPECT_STREQ(a8.data(), iteratorConstruct.c_str());
	EXPECT_EQ(iteratorConstruct.size(), 8);

	StaticString<32> cStrConstruct("aaaaaaaa");
	EXPECT_STREQ(a8.data(), cStrConstruct.c_str());
	EXPECT_EQ(cStrConstruct.size(), 8);

	StaticString<32> svConstruct(a8);
	EXPECT_STREQ(a8.data(), svConstruct.c_str());
	EXPECT_EQ(svConstruct.size(), 8);

	StaticString<32> posCountSVConstruct(a8, 3, 2);
	EXPECT_EQ(a8.substr(3, 2), posCountSVConstruct.view());
	EXPECT_EQ(posCountSVConstruct.size(), 2);

	StaticString<32> copyConstruct(svConstruct);
	EXPECT_STREQ(a8.data(), copyConstruct.c_str());
	EXPECT_EQ(copyConstruct.size(), 8);

	StaticString<32> posCopyConstruct(svConstruct, 3);
	EXPECT_EQ(a8.substr(3), posCopyConstruct.view());
	EXPECT_EQ(posCopyConstruct.size(), 8 - 3);

	StaticString<32> posCountCopyConstruct(svConstruct, 3, 2);
	EXPECT_EQ(a8.substr(3, 2), posCountCopyConstruct.view());
	EXPECT_EQ(posCountCopyConstruct.size(), 2);

	StaticString<32> stringConstruct(std::string(a8.data(), a8.size()));
	EXPECT_STREQ(a8.data(), copyConstruct.c_str());
	EXPECT_EQ(copyConstruct.size(), 8);

	StaticString<32> ilistConstruct({ 'a', 'a', 'a', 'a', 'a', 'a', 'a', 'a' });
	EXPECT_STREQ(a8.data(), ilistConstruct.c_str());
	EXPECT_EQ(ilistConstruct.size(), 8);
}

TEST(StaticString, Assignment) {
	StaticString<32> str1({ 'a', 's', 'd', 'f' });
	StaticString<32> str2;

	str2 = str1;
	EXPECT_STREQ(str1.data(), str2.data()) << "operator=(const StaticString &str)";
	EXPECT_EQ(str1.size(), str2.size()) << "operator=(const StaticString &str)";

	str2 = str1.string();
	EXPECT_STREQ(str1.data(), str2.data()) << "operator=(std::string) implicit";
	EXPECT_EQ(str1.size(), str2.size()) << "operator=(std::string) implicit";

	str2 = str1.view();
	EXPECT_STREQ(str1.data(), str2.data()) << "operator=(const string_view_like &str)";
	EXPECT_EQ(str1.size(), str2.size()) << "operator=(const string_view_like &str)";

	str2 = str1.data();
	EXPECT_STREQ(str1.data(), str2.data()) << "operator=(const CharT *s)";
	EXPECT_EQ(str1.size(), str2.size()) << "operator=(const CharT *s)";

	str2 = { 'a', 's', 'd', 'f' };
	EXPECT_STREQ(str1.data(), str2.data()) << "operator=(std::initializer_list<CharT> ilist)";
	EXPECT_EQ(str1.size(), str2.size()) << "operator=(std::initializer_list<CharT> ilist)";

	str2 = 'a';
	EXPECT_EQ(str2.size(), 1) << "operator=(CharT ch)";
	EXPECT_EQ(str2.at(0), 'a') << "operator=(CharT ch)";

	str2.assign(str1);
	EXPECT_STREQ(str2.data(), str1.data()) << "assign(const StaticString &str)";
	EXPECT_EQ(str2.size(), str1.size()) << "assign(const StaticString &str)";

	str2.assign(5, 'z');
	EXPECT_STREQ(str2.data(), "zzzzz") << "assign(size_type count, CharT ch)";
	EXPECT_EQ(str2.size(), 5) << "assign(size_type count, CharT ch)";

	str2.assign(str1.data(), str1.size());
	EXPECT_STREQ(str2.data(), str1.data()) << "assign(const CharT *s, size_type count)";
	EXPECT_EQ(str2.size(), str1.size()) << "assign(const CharT *s, size_type count)";

	str2.assign(str1.data());
	EXPECT_STREQ(str2.data(), str1.data()) << "assign(const CharT *s)";
	EXPECT_EQ(str2.size(), str1.size()) << "assign(const CharT *s)";

	str2.assign(str1.view());
	EXPECT_STREQ(str2.data(), str1.data()) << "assign(const string_view_like &sv)";
	EXPECT_EQ(str2.size(), str1.size()) << "assign(const string_view_like &sv)";

	str2.assign(str1.string());
	EXPECT_STREQ(str2.data(), str1.data()) << "assign(std::string) implicit";
	EXPECT_EQ(str2.size(), str1.size()) << "assign(std::string) implicit";

	str2.assign(str1.view(), 1, 1);
	EXPECT_EQ(str2.view(), str1.view().substr(1, 1)) << "assign(const string_view_like &sv, size_type pos, size_type count)";
	EXPECT_EQ(str2.size(), 1) << "assign(const string_view_like &sv, size_type pos, size_type count)";

	str2.assign(str1, 1, 1);
	EXPECT_EQ(str2.view(), str1.view().substr(1, 1)) << "assign(const StaticString &str, size_type pos, size_type count)";
	EXPECT_EQ(str2.size(), 1) << "assign(const StaticString &str, size_type pos, size_type count)";

	str2.assign(str1.begin(), str1.end());
	EXPECT_STREQ(str2.data(), str1.data()) << "assign(InputIt first, InputIt last)";
	EXPECT_EQ(str2.size(), str1.size()) << "assign(InputIt first, InputIt last)";

	str2.assign({ 'a', 's', 'd', 'f' });
	EXPECT_STREQ(str2.data(), str1.data()) << "assign(std::initializer_list<CharT> ilist)";
	EXPECT_EQ(str2.size(), str1.size()) << "assign(std::initializer_list<CharT> ilist)";
}

TEST(StaticString, Iterators) {
	StaticString<32> str1("asdf");
	std::string str2(str1.string());
	StaticString<32>::const_iterator static_string_iterator;
	std::string::const_iterator std_iterator;
	for (static_string_iterator = str1.begin(), std_iterator = str2.begin();
			static_string_iterator != str1.end();
			++static_string_iterator, ++std_iterator) {
		EXPECT_EQ(*static_string_iterator, *std_iterator);
	}

	StaticString<32>::const_reverse_iterator static_string_reverse_iterator;
	std::string::const_reverse_iterator std_reverse_iterator;
	for (static_string_reverse_iterator = str1.rbegin(), std_reverse_iterator = str2.rbegin();
			static_string_reverse_iterator != str1.rend();
			++static_string_reverse_iterator, ++std_reverse_iterator) {
		EXPECT_EQ(*static_string_reverse_iterator, *std_reverse_iterator);
	}
}

TEST(StaticString, Insert) {
	constexpr StaticString<32> str1_("asdf");
	StaticString<32> str1(str1_);
	std::string str2(str1_.string());

	str1.insert(2, 5, 'z');
	str2.insert(2, 5, 'z');
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(size_type index, size_tpye count, CharT ch)";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(size_type index, size_type count, CharT ch)";
	str1 = str1_;
	str2 = str1_.string();

	str1.insert(2, "insert");
	str2.insert(2, "insert");
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(size_type index, const CharT *s)";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(size_type index, const CharT *s)";
	str1 = str1_;
	str2 = str1_.string();

	str1.insert(2, "insert", 3);
	str2.insert(2, "insert", 3);
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(size_type index, const CharT *s, size_type count)";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(size_type index, const CharT *s, size_type count)";
	str1 = str1_;
	str2 = str1_.string();

	str1.insert(2, str1_);
	str2.insert(2, str1_.string());
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(size_type index, const StaticString &str)";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(size_type index, const StaticString &str)";
	str1 = str1_;
	str2 = str1_.string();

	str1.insert(2, str1_.string());
	str2.insert(2, str1_.string());
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(size_type index, std::string) implicit";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(size_type index, std::string) implicit";
	str1 = str1_;
	str2 = str1_.string();

	str1.insert(2, str1_, 1, 1);
	str2.insert(2, str1_.string(), 1, 1);
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(size_type index, const StaticString &str, size_type pos, size_type count)";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(size_type index, cosnt StaticString &str, size_type pos, size_type count)";
	str1 = str1_;
	str2 = str1_.string();

	str1.insert(str1.begin() + 1, 'z');
	str2.insert(str2.begin() + 1, 'z');
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(iterator pos, CharT ch)";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(iterator pos, CharT ch)";
	str1 = str1_;
	str2 = str1_.string();

	str1.insert(str1.begin() + 1, 10, 'c');
	str2.insert(str2.begin() + 1, 10, 'c');
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(iterator pos, size_tpye count, CharT ch)";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(iterator pos, size_tpye count, CharT ch)";
	str1 = str1_;
	str2 = str1_.string();

	str1.insert(str1.begin() + 1, str1_.cbegin(), str1_.cend());
	str2.insert(str2.begin() + 1, str1_.cbegin(), str1_.cend());
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(iterator pos, InputIt first, InputIt last)";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(iterator pos, InputIt first, InputIt last)";
	str1 = str1_;
	str2 = str1_.string();

	str1.insert(str1.begin() + 1, { 'a', 'b', 'c', 'd' });
	str2.insert(str2.begin() + 1, { 'a', 'b', 'c', 'd' });
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(iterator pos, std::initializer_list<ChaT> ilist)";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(iterator pos, std::initializer_list<ChaT> ilist)";
	str1 = str1_;
	str2 = str1_.string();

	str1.insert(2, str1_.view());
	str2.insert(2, str1_.view());
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(size_type index, const string_view_like &sv)";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(size_type index, const string_view_like &sv)";
	str1 = str1_;
	str2 = str1_.string();

	str1.insert(2, str1_.view(), 1, 1);
	str2.insert(2, str1_.view(), 1, 1);
	EXPECT_STREQ(str1.data(), str2.data()) << "insert(size_type index, const string_view_like &sv, size_type sv_index, size_type count)";
	EXPECT_EQ(str1.size(), str2.size()) << "insert(size_type index, const string_view_like &sv, size_type sv_index, size_type count)";
	str1 = str1_;
	str2 = str1_.string();
}

TEST(StaticString, Append) {
	constexpr StaticString<32> str1_("asdf");
	StaticString<32> str1(str1_);
	std::string str2(str1_.string());

	str1.push_back('z');
	str2.push_back('z');
	EXPECT_STREQ(str1.data(), str2.data()) << "push_back(CharT ch)";
	EXPECT_EQ(str1.size(), str2.size()) << "push_back(CharT ch)";
	str1 = str1_;
	str2 = str1_.string();

	str1.append(5, 'z');
	str2.append(5, 'z');
	EXPECT_STREQ(str1.data(), str2.data()) << "append(size_tpye count, CharT ch)";
	EXPECT_EQ(str1.size(), str2.size()) << "append(size_type count, CharT ch)";
	str1 = str1_;
	str2 = str1_.string();

	str1.append("append", 3);
	str2.append("append", 3);
	EXPECT_STREQ(str1.data(), str2.data()) << "append(const CharT *s, size_type count)";
	EXPECT_EQ(str1.size(), str2.size()) << "append(const CharT *s, size_type count)";
	str1 = str1_;
	str2 = str1_.string();

	str1.append("append");
	str2.append("append");
	EXPECT_STREQ(str1.data(), str2.data()) << "append(const CharT *s)";
	EXPECT_EQ(str1.size(), str2.size()) << "append(const CharT *s)";
	str1 = str1_;
	str2 = str1_.string();

	str1.append(str1_.view());
	str2.append(str1_.view());
	EXPECT_STREQ(str1.data(), str2.data()) << "append(const string_view_like &sv)";
	EXPECT_EQ(str1.size(), str2.size()) << "append(const string_view_like &sv)";
	str1 = str1_;
	str2 = str1_.string();

	str1.append(str1_.view(), 1, 1);
	str2.append(str1_.view(), 1, 1);
	EXPECT_STREQ(str1.data(), str2.data()) << "append(const string_view_like &sv, size_type sv_index, size_type count)";
	EXPECT_EQ(str1.size(), str2.size()) << "append(const string_view_like &sv, size_type sv_index, size_type count)";
	str1 = str1_;
	str2 = str1_.string();

	str1.append(str1_);
	str2.append(str1_.string());
	EXPECT_STREQ(str1.data(), str2.data()) << "append(const StaticString &str)";
	EXPECT_EQ(str1.size(), str2.size()) << "append(const StaticString &str)";
	str1 = str1_;
	str2 = str1_.string();

	str1.append(str1_.string());
	str2.append(str1_.string());
	EXPECT_STREQ(str1.data(), str2.data()) << "append(std::string) implicit";
	EXPECT_EQ(str1.size(), str2.size()) << "append(std::string) implicit";
	str1 = str1_;
	str2 = str1_.string();

	str1.append(str1_, 1, 1);
	str2.append(str1_.string(), 1, 1);
	EXPECT_STREQ(str1.data(), str2.data()) << "append(const StaticString &str, size_type pos, size_type count)";
	EXPECT_EQ(str1.size(), str2.size()) << "append(cosnt StaticString &str, size_type pos, size_type count)";
	str1 = str1_;
	str2 = str1_.string();

	str1.append(10, 'c');
	str2.append(10, 'c');
	EXPECT_STREQ(str1.data(), str2.data()) << "append(size_tpye count, CharT ch)";
	EXPECT_EQ(str1.size(), str2.size()) << "append(size_tpye count, CharT ch)";
	str1 = str1_;
	str2 = str1_.string();

	str1.append(str1_.cbegin(), str1_.cend());
	str2.append(str1_.cbegin(), str1_.cend());
	EXPECT_STREQ(str1.data(), str2.data()) << "append(InputIt first, InputIt last)";
	EXPECT_EQ(str1.size(), str2.size()) << "append(InputIt first, InputIt last)";
	str1 = str1_;
	str2 = str1_.string();

	str1.append({ 'a', 'b', 'c', 'd' });
	str2.append({ 'a', 'b', 'c', 'd' });
	EXPECT_STREQ(str1.data(), str2.data()) << "append(std::initializer_list<ChaT> ilist)";
	EXPECT_EQ(str1.size(), str2.size()) << "append(std::initializer_list<ChaT> ilist)";
	str1 = str1_;
	str2 = str1_.string();
}

TEST(StaticString, Copy) {
	constexpr StaticString<32> str1 = "string for copy";
	char out[33];
	std::fill_n(out, 33, 0);

	str1.copy(out, str1.size());
	EXPECT_STREQ(str1.data(), out) << "copy(CharT *out, size_type count, size_type pos)";
}

TEST(StaticString, Swap) {
	constexpr StaticString<32> str1 = "string one for swap";
	constexpr StaticString<32> str2 = "string two for swap";
	StaticString<32> str3 = str1;
	StaticString<32> str4 = str2;

	str3.swap(str4);
	EXPECT_STREQ(str1.data(), str4.data()) << "swap(const StaticString &str)";
	EXPECT_STREQ(str2.data(), str3.data()) << "swap(const StaticString &str)";
}

TEST(StaticString, Format) {
}

