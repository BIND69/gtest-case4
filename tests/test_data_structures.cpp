#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "data_structures.h"

using ::testing::Return;
using ::testing::Throw;
using ::testing::InSequence;

// ---------------- Мок-классы для интерфейсов ----------------

template <typename T>
class MockQueue : public IQueue<T> {
public:
    MOCK_METHOD(void, push, (const T& value), (override));
    MOCK_METHOD(T, pop, (), (override));
};

template <typename T>
class MockHeap : public IHeap<T> {
public:
    MOCK_METHOD(void, push, (const T& value), (override));
    MOCK_METHOD(T, pop, (), (override));
};

template <typename T>
class MockBinaryTree : public IBinaryTree<T> {
public:
    MOCK_METHOD(void, push, (const T& value), (override));
    MOCK_METHOD(void, pop, (const T& value), (override));
    MOCK_METHOD(bool, search, (const T& value), (const, override));
};

// ---------------- Тесты для Queue (FIFO) ----------------

TEST(QueueTest, PushAndPopFIFO) {
    MockQueue<int> queue;
    {
        InSequence seq;
        EXPECT_CALL(queue, push(10)).Times(1);
        EXPECT_CALL(queue, push(20)).Times(1);
        EXPECT_CALL(queue, pop()).WillOnce(Return(10));
        EXPECT_CALL(queue, pop()).WillOnce(Return(20));
    }

    queue.push(10);
    queue.push(20);
    EXPECT_EQ(queue.pop(), 10);
    EXPECT_EQ(queue.pop(), 20);
}

TEST(QueueTest, PopFromEmptyQueueThrows) {
    MockQueue<int> queue;
    EXPECT_CALL(queue, pop()).WillOnce(Throw(std::underflow_error("Queue is empty")));

    EXPECT_THROW(queue.pop(), std::underflow_error);
}

// ---------------- Тесты для Heap (Max-Heap контракт) ----------------

TEST(HeapTest, PushAndPopReturnsMaxElement) {
    MockHeap<int> heap;
    {
        InSequence seq;
        EXPECT_CALL(heap, push(5)).Times(1);
        EXPECT_CALL(heap, push(30)).Times(1);
        EXPECT_CALL(heap, push(15)).Times(1);
        EXPECT_CALL(heap, pop()).WillOnce(Return(30));
        EXPECT_CALL(heap, pop()).WillOnce(Return(15));
        EXPECT_CALL(heap, pop()).WillOnce(Return(5));
    }

    heap.push(5);
    heap.push(30);
    heap.push(15);
    EXPECT_EQ(heap.pop(), 30);
    EXPECT_EQ(heap.pop(), 15);
    EXPECT_EQ(heap.pop(), 5);
}

TEST(HeapTest, PopFromEmptyHeapThrows) {
    MockHeap<int> heap;
    EXPECT_CALL(heap, pop()).WillOnce(Throw(std::underflow_error("Heap is empty")));

    EXPECT_THROW(heap.pop(), std::underflow_error);
}

// ---------------- Тесты для BinaryTree ----------------

TEST(BinaryTreeTest, PushAndSearchExistingElement) {
    MockBinaryTree<int> tree;
    EXPECT_CALL(tree, push(42)).Times(1);
    EXPECT_CALL(tree, search(42)).WillOnce(Return(true));
    EXPECT_CALL(tree, search(99)).WillOnce(Return(false));

    tree.push(42);
    EXPECT_TRUE(tree.search(42));
    EXPECT_FALSE(tree.search(99));
}

TEST(BinaryTreeTest, PopRemovesElementFromTree) {
    MockBinaryTree<int> tree;
    {
        InSequence seq;
        EXPECT_CALL(tree, push(10)).Times(1);
        EXPECT_CALL(tree, search(10)).WillOnce(Return(true));
        EXPECT_CALL(tree, pop(10)).Times(1);
        EXPECT_CALL(tree, search(10)).WillOnce(Return(false));
    }

    tree.push(10);
    ASSERT_TRUE(tree.search(10));
    tree.pop(10);
    EXPECT_FALSE(tree.search(10));
}

TEST(BinaryTreeTest, PopNonExistentElementThrows) {
    MockBinaryTree<int> tree;
    EXPECT_CALL(tree, pop(100)).WillOnce(Throw(std::out_of_range("Element not found")));

    EXPECT_THROW(tree.pop(100), std::out_of_range);
}