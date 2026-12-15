#include <gtest.h>
#include <sstream>
#include <string>
#include <utility>
#include "forward_list.h"

TEST(ForwardListTest, DefaultConstructorIsEmpty) {
    ForwardList<int> list;
    EXPECT_TRUE(list.empty());
    EXPECT_THROW(list.front(), std::out_of_range);
    EXPECT_THROW(list.pop_front(), std::out_of_range);
}

TEST(ForwardListTest, FillConstructor) {
    ForwardList<int> list(4, 7);
    ForwardList<int> expected = {7, 7, 7, 7};
    EXPECT_EQ(list, expected);
}

TEST(ForwardListTest, PushAndPopFront) {
    ForwardList<int> list;
    list.push_front(3);
    list.push_front(2);
    list.push_front(1);

    EXPECT_EQ(list.front(), 1);
    list.pop_front();
    EXPECT_EQ(list.front(), 2);
    list.pop_front();
    EXPECT_EQ(list.front(), 3);
    list.pop_front();
    EXPECT_TRUE(list.empty());
}

TEST(ForwardListTest, CopyConstructorAndAssignmentAreDeep) {
    ForwardList<int> original = {1, 2, 3};
    ForwardList<int> copy(original);
    EXPECT_EQ(original, copy);

    copy.front() = 99;
    EXPECT_EQ(original.front(), 1);
    EXPECT_EQ(copy.front(), 99);

    ForwardList<int> assigned;
    assigned = original;
    EXPECT_EQ(assigned, original);
    assigned.pop_front();
    EXPECT_EQ(original.front(), 1);
}

TEST(ForwardListTest, MoveConstructorAndAssignment) {
    ForwardList<int> source = {10, 20, 30};
    ForwardList<int> moved(std::move(source));

    ForwardList<int> expected = {10, 20, 30};
    EXPECT_EQ(moved, expected);
    EXPECT_TRUE(source.empty());

    ForwardList<int> target = {1, 2};
    target = std::move(moved);
    EXPECT_EQ(target, expected);
    EXPECT_TRUE(moved.empty());
}

TEST(ForwardListTest, InsertAndEraseAfter) {
    ForwardList<int> list = {1, 3, 4};
    auto it = list.find(1);
    ASSERT_NE(it, list.end());

    list.insert_after(it, 2);
    ForwardList<int> expected1 = {1, 2, 3, 4};
    EXPECT_EQ(list, expected1);

    list.erase_after(it); // delete 2
    ForwardList<int> expected2 = {1, 3, 4};
    EXPECT_EQ(list, expected2);

    EXPECT_THROW(list.insert_after(list.end(), 10), std::out_of_range);

    auto lastIt = list.find(4);
    ASSERT_NE(lastIt, list.end());
    EXPECT_THROW(list.erase_after(lastIt), std::out_of_range);
    EXPECT_THROW(list.erase_after(list.end()), std::out_of_range);
}

TEST(ForwardListTest, ClearAndReuse) {
    ForwardList<int> list = {1, 2, 3};
    list.clear();
    EXPECT_TRUE(list.empty());

    list.push_front(100);
    EXPECT_EQ(list.front(), 100);
}

TEST(ForwardListTest, RangeBasedForModification) {
    ForwardList<int> list = {1, 2, 3};
    for (auto& el : list) {
        el *= 10;
    }
    ForwardList<int> expected = {10, 20, 30};
    EXPECT_EQ(list, expected);
}

TEST(ForwardListTest, ConstIteratorAndConstFind) {
    const ForwardList<int> list = {5, 10, 15};
    EXPECT_EQ(list.front(), 5);

    int sum = 0;
    for (auto it = list.cbegin(); it != list.cend(); ++it) {
        sum += *it;
    }
    EXPECT_EQ(sum, 30);

    auto found = list.find(10);
    ASSERT_NE(found, list.cend());
    EXPECT_EQ(*found, 10);
    EXPECT_EQ(list.find(999), list.cend());
}

TEST(Task10PrintReverseTest, EmptyList) {
    ForwardList<int> list;
    std::ostringstream oss;
    list.printReverse(oss);

    EXPECT_EQ(oss.str(), "");
    EXPECT_TRUE(list.empty());
}

TEST(Task10PrintReverseTest, SingleElement) {
    ForwardList<int> list = {42};
    std::ostringstream oss;
    list.printReverse(oss);

    EXPECT_EQ(oss.str(), "42");
    ForwardList<int> expected = {42};
    EXPECT_EQ(list, expected);
}

TEST(Task10PrintReverseTest, MultipleElementsAndPreservesOrder) {
    ForwardList<int> list = {1, 2, 3, 4, 5};
    ForwardList<int> snapshot = list;
    std::ostringstream oss;

    list.printReverse(oss);

    EXPECT_EQ(oss.str(), "5 4 3 2 1");
    EXPECT_EQ(list, snapshot);
}

TEST(Task10PrintReverseTest, WorksWithStringsAndCustomSeparator) {
    ForwardList<std::string> list = {"first", "second", "third"};
    std::ostringstream oss;

    list.printReverse(oss, " -> ");

    EXPECT_EQ(oss.str(), "third -> second -> first");
    EXPECT_EQ(list.front(), "first");
}

TEST(Task10PrintReverseTest, RepeatedCallsGiveSameResult) {
    ForwardList<int> list = {10, 20, 30};
    std::ostringstream oss1, oss2;

    list.printReverse(oss1);
    list.printReverse(oss2);

    EXPECT_EQ(oss1.str(), "30 20 10");
    EXPECT_EQ(oss2.str(), "30 20 10");
}


TEST(ForwardListStressTest, PushPopAndClear100kElements) {
    const int N = 100000;
    ForwardList<int> list;

    for (int i = 0; i < N; ++i) {
        list.push_front(i);
    }
    EXPECT_EQ(list.front(), N - 1);

    for (int i = 0; i < N / 2; ++i) {
        list.pop_front();
    }
    EXPECT_EQ(list.front(), N - 1 - N / 2);

    list.clear();
    EXPECT_TRUE(list.empty());
}

TEST(ForwardListStressTest, CopyAndMove50kElements) {
    const size_t N = 50000;
    ForwardList<int> original(N, 7);

    ForwardList<int> copy(original);
    EXPECT_EQ(original, copy);

    ForwardList<int> moved(std::move(copy));
    EXPECT_TRUE(copy.empty());
    EXPECT_EQ(moved, original);
}

TEST(Task10PrintReverseTest, StressTest50kElements) {
    const int N = 50000;
    ForwardList<int> list;
    std::ostringstream expected;

    for (int i = 1; i <= N; ++i) {
        list.push_front(i); // в списке будет: N, N-1, ..., 2, 1
        expected << i;
        if (i < N) {
            expected << " ";
        }
    }

    std::ostringstream actual;
    list.printReverse(actual, " "); // должен вывести: 1 2 ... N-1 N

    EXPECT_EQ(actual.str(), expected.str());
    EXPECT_EQ(list.front(), N);
}