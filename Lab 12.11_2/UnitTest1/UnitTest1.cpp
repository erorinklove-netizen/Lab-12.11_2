#include "pch.h"
#include "CppUnitTest.h"
// Вкажіть правильний шлях до вашого файлу або просто скопіюйте структури сюди для тесту
#include "D:\education\Lab 12.11_2\Lab 12.11_2.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab1211Tests
{
	TEST_CLASS(MazeTreeTests)
	{
	public:

		// Тест 1: Перевірка вставки та пошуку в дереві лабіринту
		TEST_METHOD(TestMazeTreeStructure)
		{
			TreeNode* testMaze = nullptr;
			// Додаємо клітинку (0,0) як прохід (true)
			testMaze = insertTreeNode(testMaze, { 0, 0 }, true);
			// Додаємо клітинку (0,1) як стіну (false)
			testMaze = insertTreeNode(testMaze, { 0, 1 }, false);

			Assert::IsTrue(checkIsCellOpen(testMaze, 0, 0));
			Assert::IsFalse(checkIsCellOpen(testMaze, 0, 1));
		}

		// Тест 2: Перевірка дерева відвіданих клітинок (visitedTree)
		TEST_METHOD(TestVisitedTreeLogic)
		{
			TreeNode* visited = nullptr;
			Point p = { 5, 5 };

			// Спочатку дерево порожнє, клітинка не відвідана
			Assert::IsFalse(isAlreadyVisited(visited, 5, 5));

			// Додаємо клітинку в дерево "відвіданих"
			visited = insertTreeNode(visited, p, true);

			// Тепер вона має знайтися
			Assert::IsTrue(isAlreadyVisited(visited, 5, 5));
		}

		// Тест 3: Перевірка логіки ключів (сортування в дереві)
		TEST_METHOD(TestTreeSorting)
		{
			TreeNode* root = nullptr;
			root = insertTreeNode(root, { 1, 0 }, true); // Ключ 1000
			root = insertTreeNode(root, { 0, 5 }, true); // Ключ 5 (піде вліво)
			root = insertTreeNode(root, { 2, 0 }, true); // Ключ 2000 (піде вправо)

			Assert::IsNotNull(root->left);
			Assert::AreEqual(0, root->left->coord.row);
			Assert::AreEqual(5, root->left->coord.col);

			Assert::IsNotNull(root->right);
			Assert::AreEqual(2, root->right->coord.row);
		}
	};
}