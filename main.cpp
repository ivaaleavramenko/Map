#include <gtest/gtest.h>
#include "Map.hpp"
#include <string>


// Тесты

TEST(MapTest, DefaultConstructor) {
    Map<int, std::string> m;
    EXPECT_TRUE(m.empty());
    EXPECT_EQ(m.size(), 0);
}

TEST(MapTest, InsertAndSize) {
    Map<int, std::string> m;
    m.insert(Map<int, std::string>::value_type(1, "one"));
    m.insert(Map<int, std::string>::value_type(2, "two"));
    EXPECT_EQ(m.size(), 2);
}

TEST(MapTest, AccessOperator) {
    Map<int, std::string> m;
    m[1] = "one";
    m[2] = "two";
    EXPECT_EQ(m[1], "one");
    EXPECT_EQ(m[2], "two");
}

TEST(MapTest, AtMethod) {
    Map<int, std::string> m;
    m.insert(Map<int, std::string>::value_type(1, "one"));
    EXPECT_EQ(m.at(1), "one");
    EXPECT_THROW(m.at(999), std::out_of_range);
}

TEST(MapTest, EraseByKey) {
    Map<int, std::string> m;
    m[1] = "one";
    m[2] = "two";
    EXPECT_EQ(m.erase(1), 1);
    EXPECT_EQ(m.size(), 1);
    EXPECT_EQ(m.erase(999), 0);
}

TEST(MapTest, EraseByIterator) {
    Map<int, std::string> m;
    m[1] = "one";
    m[2] = "two";
    Map<int, std::string>::iterator it = m.find(1);
    m.erase(it);
    EXPECT_EQ(m.size(), 1);
    EXPECT_EQ(m.find(1), m.end());
}

TEST(MapTest, Clear) {
    Map<int, std::string> m;
    m[1] = "one";
    m[2] = "two";
    m.clear();
    EXPECT_TRUE(m.empty());
    EXPECT_EQ(m.size(), 0);
}

TEST(MapTest, Iterator) {
    Map<int, std::string> m;
    m[1] = "one";
    m[2] = "two";
    Map<int, std::string>::iterator it = m.begin();
    EXPECT_EQ(it->first, 1);
    EXPECT_EQ((++it)->first, 2);
    EXPECT_EQ(++it, m.end());
}

TEST(MapTest, ConstIterator) {
    Map<int, std::string> m;
    m[1] = "one";
    const Map<int, std::string>& cm = m;
    Map<int, std::string>::const_iterator it = cm.begin();
    EXPECT_EQ(it->first, 1);
    EXPECT_EQ(it->second, "one");
}

TEST(MapTest, ReverseIterator) {
    Map<int, std::string> m;
    m[1] = "one";
    m[2] = "two";
    Map<int, std::string>::reverse_iterator rit = m.rbegin();
    EXPECT_EQ(rit->first, 2);
    EXPECT_EQ((++rit)->first, 1);
    EXPECT_EQ(++rit, m.rend());
}

TEST(MapTest, FindAndCount) {
    Map<int, std::string> m;
    m[1] = "one";
    EXPECT_NE(m.find(1), m.end());
    EXPECT_EQ(m.find(999), m.end());
    EXPECT_EQ(m.count(1), 1);
    EXPECT_EQ(m.count(999), 0);
}

TEST(MapTest, CopyConstructor) {
    Map<int, std::string> m1;
    m1[1] = "one";
    Map<int, std::string> m2(m1);
    EXPECT_EQ(m2.size(), 1);
    EXPECT_EQ(m2[1], "one");
}

TEST(MapTest, AssignmentOperator) {
    Map<int, std::string> m1;
    m1[1] = "one";
    Map<int, std::string> m2;
    m2 = m1;
    EXPECT_EQ(m2.size(), 1);
    EXPECT_EQ(m2[1], "one");
}

TEST(MapTest, Swap) {
    Map<int, std::string> m1;
    m1[1] = "one";
    Map<int, std::string> m2;
    m2[2] = "two";
    m1.swap(m2);
    EXPECT_EQ(m1.size(), 1);
    EXPECT_EQ(m1[2], "two");
    EXPECT_EQ(m2.size(), 1);
    EXPECT_EQ(m2[1], "one");
}

TEST(MapTest, LowerBound) {
    Map<int, std::string> m;
    m[1] = "one";
    m[3] = "three";
    m[5] = "five";

    Map<int, std::string>::iterator lb = m.lower_bound(2);
    EXPECT_EQ(lb->first, 3);

    lb = m.lower_bound(3);
    EXPECT_EQ(lb->first, 3);

    lb = m.lower_bound(6);
    EXPECT_EQ(lb, m.end());
}

TEST(MapTest, UpperBound) {
    Map<int, std::string> m;
    m[1] = "one";
    m[3] = "three";
    m[5] = "five";

    Map<int, std::string>::iterator ub = m.upper_bound(2);
    EXPECT_EQ(ub->first, 3);

    ub = m.upper_bound(3);
    EXPECT_EQ(ub->first, 5);

    ub = m.upper_bound(5);
    EXPECT_EQ(ub, m.end());
}

TEST(MapTest, EqualRange) {
    Map<int, std::string> m;
    m[1] = "one";
    m[3] = "three";
    std::pair<Map<int, std::string>::iterator, Map<int, std::string>::iterator> p = m.equal_range(2);
    EXPECT_EQ(p.first->first, 3);
    EXPECT_EQ(p.second->first, 3);
}

TEST(MapTest, ComparisonOperators) {
    Map<int, std::string> m1;
    m1[1] = "one";
    Map<int, std::string> m2;
    m2[1] = "one";
    EXPECT_TRUE(m1 == m2);
    m2[2] = "two";
    EXPECT_TRUE(m1 < m2);
}
