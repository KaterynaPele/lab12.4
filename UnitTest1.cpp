#include "pch.h"
#include "CppUnitTest.h"
#include "../lab12.4.cpp"
#include <fstream>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestInputAndSort)
		{
			const string testFile = "test.dat";

			// Створимо тестові дані
			ofstream fout(testFile, ios::binary);
			Assert::IsTrue(fout.is_open());

			Price p1 = { "banana", "shopA", 12.5 };
			Price p2 = { "apple", "shopB", 8.0 };
			Price p3 = { "carrot", "shopA", 5.0 };

			fout.write((char*)&p1, sizeof(Price));
			fout.write((char*)&p2, sizeof(Price));
			fout.write((char*)&p3, sizeof(Price));
			fout.close();

			// Сортування
			sortData(testFile);

			// Перевірка порядку записів
			fstream fin(testFile, ios::binary | ios::in);
			Assert::IsTrue(fin.is_open());

			Price r;

			fin.read((char*)&r, sizeof(Price));
			Assert::AreEqual(string(r.product), string("apple"));   // перший запис після сортування

			fin.read((char*)&r, sizeof(Price));
			Assert::AreEqual(string(r.product), string("banana"));  // другий запис

			fin.read((char*)&r, sizeof(Price));
			Assert::AreEqual(string(r.product), string("carrot"));  // третій запис

			fin.close();
		}

		TEST_METHOD(TestShowShopProducts)
		{
			const string testFile = "test.dat";

			// Тест для магазину "shopA"
			ifstream fin(testFile, ios::binary);
			Assert::IsTrue(fin.is_open());

			Price p;
			int count = 0;
			while (fin.read((char*)&p, sizeof(Price))) {
				if (string(p.shop) == "shopA") count++;
			}
			fin.close();

			Assert::AreEqual(2, count);  // у shopA має бути 2 товари
		}
	};
}